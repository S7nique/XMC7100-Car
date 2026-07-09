#!/usr/bin/env bash
set -e
source /root/originbot_nav/ros_env.sh
MAP="${1:-/root/originbot_nav/maps/my_map.yaml}"
if [ ! -f "$MAP" ]; then
  echo "Map file not found: $MAP" >&2
  echo "Save a map first, for example: /root/originbot_nav/save_map.sh my_map" >&2
  exit 1
fi
ros2 launch hobot_nav2 hobot_nav2_bringup.launch.py \
  map:="$MAP" \
  params_file:=/root/originbot_nav/params/hobot_nav2_xmc.yaml
