#!/usr/bin/env bash
source /opt/ros/foxy/setup.bash
source /home/songqi/dev_ws/install/setup.bash
export ROS_DOMAIN_ID="${ROS_DOMAIN_ID:-0}"
export RMW_IMPLEMENTATION=rmw_fastrtps_cpp
export FASTRTPS_DEFAULT_PROFILES_FILE=/home/songqi/originbot_nav/fastdds_udp.xml
export FASTDDS_DEFAULT_PROFILES_FILE=/home/songqi/originbot_nav/fastdds_udp.xml
