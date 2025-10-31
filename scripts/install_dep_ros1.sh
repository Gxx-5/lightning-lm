#!/bin/bash
# Lightning-LM 依赖安装脚本 for ROS 1 Noetic (Ubuntu 20.04)

echo "======================================"
echo "安装 Lightning-LM ROS 1 依赖"
echo "======================================"

# 安装基础依赖
echo "步骤 1/2: 安装基础依赖..."
sudo apt install -y \
    libopencv-dev \
    libpcl-dev \
    pcl-tools \
    libyaml-cpp-dev \
    libgoogle-glog-dev \
    libgflags-dev

# 安装 ROS 1 依赖
echo "步骤 2/2: 安装 ROS 1 相关依赖..."
sudo apt install -y \
    ros-noetic-pcl-conversions \
    ros-noetic-pcl-ros \
    ros-noetic-tf \
    ros-noetic-message-filters

echo "======================================"
echo "依赖安装完成！"
echo "======================================"
echo ""
echo "下一步："
echo "1. 确保已经 source ROS 1 环境:"
echo "   source /opt/ros/noetic/setup.bash"
echo ""
echo "2. 编译项目:"
echo "   cd /path/to/workspace"
echo "   catkin_make"
echo "   # 或使用 catkin build"
echo ""

