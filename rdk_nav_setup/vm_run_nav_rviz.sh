#!/usr/bin/env bash
set -e
source /home/songqi/originbot_nav/ros_env.sh
ros2 launch originbot_viz display_navigation.launch.py
