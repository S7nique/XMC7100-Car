#!/usr/bin/env bash
set -e
source /root/originbot_nav/ros_env.sh
echo "Topics:"
ros2 topic list | sort
echo
echo "One /odom sample:"
timeout 5 ros2 topic echo /odom 2>/dev/null | sed -n '1,80p' || true
echo
echo "One /scan sample:"
timeout 5 ros2 topic echo /scan 2>/dev/null | sed -n '1,80p' || true
echo
echo "TF tree frames should include: map, odom, base_footprint, base_link, laser_link"
