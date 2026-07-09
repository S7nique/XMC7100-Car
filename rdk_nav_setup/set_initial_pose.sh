#!/usr/bin/env bash
set -e
source /root/originbot_nav/ros_env.sh
X="${1:-0.0}"
Y="${2:-0.0}"
YAW="${3:-0.0}"
python3 - "$X" "$Y" "$YAW" <<'PY'
import math
import sys
import rclpy
from geometry_msgs.msg import PoseWithCovarianceStamped

x = float(sys.argv[1])
y = float(sys.argv[2])
yaw = float(sys.argv[3])

rclpy.init()
node = rclpy.create_node("originbot_initial_pose_cli")
pub = node.create_publisher(PoseWithCovarianceStamped, "/initialpose", 10)
msg = PoseWithCovarianceStamped()
msg.header.frame_id = "map"
msg.header.stamp = node.get_clock().now().to_msg()
msg.pose.pose.position.x = x
msg.pose.pose.position.y = y
msg.pose.pose.orientation.z = math.sin(yaw * 0.5)
msg.pose.pose.orientation.w = math.cos(yaw * 0.5)
msg.pose.covariance[0] = 0.25
msg.pose.covariance[7] = 0.25
msg.pose.covariance[35] = 0.0685
for _ in range(10):
    pub.publish(msg)
    rclpy.spin_once(node, timeout_sec=0.1)
node.destroy_node()
rclpy.shutdown()
print(f"Published initial pose: x={x}, y={y}, yaw={yaw} rad")
PY
