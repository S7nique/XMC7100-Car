#!/usr/bin/env bash
set -e
source /root/originbot_nav/ros_env.sh
python3 /root/originbot_nav/xmc7100_base_odom_bridge.py \
  --ros-args \
  -p port:=/dev/ttyS3 \
  -p baud:=115200 \
  -p wheel_base:=0.165 \
  -p max_speed_mm_s:=300
