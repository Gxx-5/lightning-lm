#!/bin/bash
# Lightning-LM 依赖安装脚本 for Ubuntu 20.04 + ROS 2 Foxy

# 安装基础依赖
sudo apt install -y libopencv-dev libpcl-dev pcl-tools libyaml-cpp-dev libgoogle-glog-dev libgflags-dev

# 尝试安装 ROS 2 依赖
# 如果遇到 404 错误，可能需要检查 ROS 源配置
sudo apt install -y ros-foxy-pcl-conversions || echo "警告: ros-foxy-pcl-conversions 安装失败，请检查 ROS 2 源配置"