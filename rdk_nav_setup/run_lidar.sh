#!/usr/bin/env bash
set -e
source /root/originbot_nav/ros_env.sh

PORT="/dev/ydlidar"
if [ ! -e "$PORT" ]; then
  PORT="$(ls /dev/ttyUSB* 2>/dev/null | head -n 1 || true)"
fi
if [ -z "$PORT" ]; then
  echo "No lidar serial device found. Expected /dev/ydlidar or /dev/ttyUSB*." >&2
  exit 1
fi

TMP_PARAM="/tmp/ydlidar_xmc.yaml"
sed "s#port: .*#port: ${PORT}#" /root/originbot_nav/params/ydlidar_xmc.yaml > "$TMP_PARAM"
echo "Using lidar port: $PORT"
ros2 launch ydlidar_ros2_driver ydlidar_launch.py params_file:="$TMP_PARAM"
