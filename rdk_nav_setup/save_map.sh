#!/usr/bin/env bash
set -e
source /root/originbot_nav/ros_env.sh
mkdir -p /root/originbot_nav/maps
NAME="${1:-my_map}"
OUT="/root/originbot_nav/maps/${NAME}"
ros2 run nav2_map_server map_saver_cli -f "$OUT"
echo "Saved map:"
echo "  ${OUT}.yaml"
echo "  ${OUT}.pgm"
