#!/usr/bin/env bash
set -e
source /root/originbot_nav/ros_env.sh
ros2 launch hobot_cartographer cartographer.launch.py
