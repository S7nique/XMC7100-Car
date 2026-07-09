#!/usr/bin/env python3
import math
import struct
import threading

import rclpy
from rclpy.node import Node
from geometry_msgs.msg import TransformStamped, Twist
from nav_msgs.msg import Odometry
from sensor_msgs.msg import Imu
from tf2_ros import StaticTransformBroadcaster, TransformBroadcaster

import serial


FRAME_HEAD = 0x55
FRAME_TAIL = 0xBB
FUNC_MOTION = 0x01
FUNC_WHEEL_FEEDBACK = 0x02
FUNC_ACC = 0x03
FUNC_GYRO = 0x04


def quat_from_yaw(yaw):
    half = yaw * 0.5
    return 0.0, 0.0, math.sin(half), math.cos(half)


def signed_speed(direction, lo, hi):
    value = lo | (hi << 8)
    return -value if direction == 0 else value


class Xmc7100BaseOdomBridge(Node):
    def __init__(self):
        super().__init__("xmc7100_base_odom_bridge")

        self.declare_parameter("port", "/dev/ttyS3")
        self.declare_parameter("baud", 115200)
        self.declare_parameter("wheel_base", 0.165)
        self.declare_parameter("max_speed_mm_s", 300)
        self.declare_parameter("odom_frame", "odom")
        self.declare_parameter("base_frame", "base_footprint")
        self.declare_parameter("base_link_frame", "base_link")
        self.declare_parameter("publish_tf", True)
        self.declare_parameter("publish_rate", 25.0)
        self.declare_parameter("accel_lsb_per_g", 4096.0)
        self.declare_parameter("gyro_lsb_per_dps", 64.0)

        self.port = self.get_parameter("port").value
        self.baud = int(self.get_parameter("baud").value)
        self.wheel_base = float(self.get_parameter("wheel_base").value)
        self.max_speed = int(self.get_parameter("max_speed_mm_s").value)
        self.odom_frame = self.get_parameter("odom_frame").value
        self.base_frame = self.get_parameter("base_frame").value
        self.base_link_frame = self.get_parameter("base_link_frame").value
        self.publish_tf = bool(self.get_parameter("publish_tf").value)
        publish_rate = float(self.get_parameter("publish_rate").value)
        self.accel_lsb_per_g = float(self.get_parameter("accel_lsb_per_g").value)
        self.gyro_lsb_per_dps = float(self.get_parameter("gyro_lsb_per_dps").value)

        self.ser = serial.Serial(self.port, self.baud, timeout=0.02)
        self.get_logger().info(f"Opened XMC7100 UART {self.port} @ {self.baud}")

        self.x = 0.0
        self.y = 0.0
        self.theta = 0.0
        self.v = 0.0
        self.w = 0.0
        self.last_feedback_time = None
        self.latest_acc = (0.0, 0.0, 0.0)
        self.latest_gyro = (0.0, 0.0, 0.0)
        self.lock = threading.Lock()
        self.reader_alive = True

        self.cmd_sub = self.create_subscription(Twist, "/cmd_vel", self.cmd_vel_cb, 10)
        self.odom_pub = self.create_publisher(Odometry, "/odom", 10)
        self.imu_pub = self.create_publisher(Imu, "/imu", 10)
        self.tf_broadcaster = TransformBroadcaster(self)
        self.static_tf_broadcaster = StaticTransformBroadcaster(self)
        self.publish_static_base_tf()

        self.last_cmd_time = self.get_clock().now()
        self.reader = threading.Thread(target=self.read_loop, daemon=True)
        self.reader.start()
        self.timer = self.create_timer(1.0 / publish_rate, self.publish_state)
        self.stop_timer = self.create_timer(0.2, self.keepalive_stop_if_needed)

    def publish_static_base_tf(self):
        if self.base_link_frame == self.base_frame:
            return
        msg = TransformStamped()
        msg.header.stamp = self.get_clock().now().to_msg()
        msg.header.frame_id = self.base_frame
        msg.child_frame_id = self.base_link_frame
        msg.transform.rotation.w = 1.0
        self.static_tf_broadcaster.sendTransform(msg)

    def encode_wheel(self, speed):
        speed = int(max(-self.max_speed, min(self.max_speed, speed)))
        direction = 0xFF if speed >= 0 else 0x00
        value = abs(speed)
        return [direction, value & 0xFF, (value >> 8) & 0xFF]

    def send_motion(self, left_mm_s, right_mm_s):
        payload = self.encode_wheel(left_mm_s) + self.encode_wheel(right_mm_s)
        checksum = sum(payload) & 0xFF
        frame = bytes([FRAME_HEAD, FUNC_MOTION, 0x06] + payload + [checksum, FRAME_TAIL])
        self.ser.write(frame)

    def cmd_vel_cb(self, msg):
        v = msg.linear.x
        w = msg.angular.z
        left = (v - w * self.wheel_base / 2.0) * 1000.0
        right = (v + w * self.wheel_base / 2.0) * 1000.0
        self.send_motion(left, right)
        self.last_cmd_time = self.get_clock().now()

    def keepalive_stop_if_needed(self):
        dt = (self.get_clock().now() - self.last_cmd_time).nanoseconds / 1e9
        if dt > 0.5:
            self.send_motion(0, 0)

    def read_loop(self):
        buf = bytearray()
        while self.reader_alive:
            try:
                data = self.ser.read(64)
                if data:
                    buf.extend(data)
                    buf = self.consume_frames(buf)
            except Exception as exc:
                self.get_logger().warn(f"UART read error: {exc}")

    def consume_frames(self, buf):
        while True:
            try:
                start = buf.index(FRAME_HEAD)
            except ValueError:
                return bytearray()
            if start:
                del buf[:start]
            if len(buf) < 5:
                return buf
            payload_len = buf[2]
            frame_len = payload_len + 5
            if len(buf) < frame_len:
                return buf
            frame = bytes(buf[:frame_len])
            del buf[:frame_len]
            if frame[-1] != FRAME_TAIL:
                continue
            payload = frame[3:-2]
            if (sum(payload) & 0xFF) != frame[-2]:
                continue
            self.handle_frame(frame[1], payload)

    def handle_frame(self, func_id, payload):
        if func_id == FUNC_WHEEL_FEEDBACK and len(payload) == 6:
            left = signed_speed(payload[0], payload[1], payload[2]) / 1000.0
            right = signed_speed(payload[3], payload[4], payload[5]) / 1000.0
            now = self.get_clock().now()
            with self.lock:
                if self.last_feedback_time is not None:
                    dt = (now - self.last_feedback_time).nanoseconds / 1e9
                    if 0.0 < dt < 0.5:
                        self.integrate(left, right, dt)
                self.last_feedback_time = now
                self.v = (left + right) * 0.5
                self.w = (right - left) / self.wheel_base
        elif func_id == FUNC_ACC and len(payload) == 6:
            vals = struct.unpack("<hhh", payload)
            scale = 9.80665 / self.accel_lsb_per_g
            with self.lock:
                self.latest_acc = tuple(v * scale for v in vals)
        elif func_id == FUNC_GYRO and len(payload) == 6:
            vals = struct.unpack("<hhh", payload)
            scale = math.pi / 180.0 / self.gyro_lsb_per_dps
            with self.lock:
                self.latest_gyro = tuple(v * scale for v in vals)

    def integrate(self, left, right, dt):
        v = (left + right) * 0.5
        w = (right - left) / self.wheel_base
        dtheta = w * dt
        heading = self.theta + dtheta * 0.5
        self.x += v * math.cos(heading) * dt
        self.y += v * math.sin(heading) * dt
        self.theta = math.atan2(math.sin(self.theta + dtheta), math.cos(self.theta + dtheta))

    def publish_state(self):
        stamp = self.get_clock().now().to_msg()
        with self.lock:
            x, y, theta, v, w = self.x, self.y, self.theta, self.v, self.w
            acc = self.latest_acc
            gyro = self.latest_gyro
        qx, qy, qz, qw = quat_from_yaw(theta)

        odom = Odometry()
        odom.header.stamp = stamp
        odom.header.frame_id = self.odom_frame
        odom.child_frame_id = self.base_frame
        odom.pose.pose.position.x = x
        odom.pose.pose.position.y = y
        odom.pose.pose.orientation.x = qx
        odom.pose.pose.orientation.y = qy
        odom.pose.pose.orientation.z = qz
        odom.pose.pose.orientation.w = qw
        odom.twist.twist.linear.x = v
        odom.twist.twist.angular.z = w
        odom.pose.covariance[0] = 0.05
        odom.pose.covariance[7] = 0.05
        odom.pose.covariance[35] = 0.1
        odom.twist.covariance[0] = 0.05
        odom.twist.covariance[35] = 0.1
        self.odom_pub.publish(odom)

        if self.publish_tf:
            tf = TransformStamped()
            tf.header.stamp = stamp
            tf.header.frame_id = self.odom_frame
            tf.child_frame_id = self.base_frame
            tf.transform.translation.x = x
            tf.transform.translation.y = y
            tf.transform.rotation.x = qx
            tf.transform.rotation.y = qy
            tf.transform.rotation.z = qz
            tf.transform.rotation.w = qw
            self.tf_broadcaster.sendTransform(tf)

        imu = Imu()
        imu.header.stamp = stamp
        imu.header.frame_id = self.base_link_frame
        imu.linear_acceleration.x = acc[0]
        imu.linear_acceleration.y = acc[1]
        imu.linear_acceleration.z = acc[2]
        imu.angular_velocity.x = gyro[0]
        imu.angular_velocity.y = gyro[1]
        imu.angular_velocity.z = gyro[2]
        imu.orientation_covariance[0] = -1.0
        self.imu_pub.publish(imu)

    def destroy_node(self):
        self.reader_alive = False
        try:
            self.send_motion(0, 0)
            self.ser.close()
        except Exception:
            pass
        super().destroy_node()


def main():
    rclpy.init()
    node = Xmc7100BaseOdomBridge()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    node.destroy_node()
    rclpy.shutdown()


if __name__ == "__main__":
    main()
