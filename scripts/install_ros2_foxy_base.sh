#!/bin/bash
# ROS 2 Foxy Base 安装脚本 for Ubuntu 20.04
# 只安装必要的包，不包含 Desktop 图形工具

set -e

echo "======================================"
echo "开始安装 ROS 2 Foxy Base"
echo "======================================"

# 1. 设置编码
echo "步骤 1/6: 设置系统编码..."
sudo apt update && sudo apt install -y locales
sudo locale-gen en_US en_US.UTF-8
sudo update-locale LC_ALL=en_US.UTF-8 LANG=en_US.UTF-8
export LANG=en_US.UTF-8

# 2. 安装必要工具
echo "步骤 2/6: 安装必要工具..."
sudo apt update && sudo apt install -y curl gnupg lsb-release

# 3. 添加 ROS 2 GPG key
echo "步骤 3/6: 添加 ROS 2 GPG 密钥..."
sudo curl -sSL https://raw.githubusercontent.com/ros/rosdistro/master/ros.key -o /usr/share/keyrings/ros-archive-keyring.gpg

# 4. 添加官方源
echo "步骤 4/6: 添加 ROS 2 官方源..."
echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/ros-archive-keyring.gpg] http://packages.ros.org/ros2/ubuntu $(lsb_release -cs) main" | sudo tee /etc/apt/sources.list.d/ros2.list > /dev/null

# 5. 更新并安装 ROS 2 Foxy Base
echo "步骤 5/6: 安装 ROS 2 Foxy Base（这会快很多）..."
sudo apt update
sudo apt install -y ros-foxy-ros-base ros-foxy-pcl-conversions

# 6. 安装开发工具
echo "步骤 6/6: 安装 colcon 编译工具..."
sudo apt install -y python3-colcon-common-extensions

# 7. 设置环境变量
echo "设置环境变量..."
if ! grep -q "source /opt/ros/foxy/setup.bash" ~/.bashrc; then
    echo "source /opt/ros/foxy/setup.bash" >> ~/.bashrc
    echo "已将 ROS 2 Foxy 环境变量添加到 ~/.bashrc"
fi

echo "======================================"
echo "ROS 2 Foxy Base 安装完成！"
echo "======================================"
echo ""
echo "请运行以下命令使环境变量生效："
echo "  source ~/.bashrc"
echo ""
echo "或者重新打开终端。"
echo ""
echo "验证安装："
echo "  ros2 --version"
echo ""
echo "注意: Base 版本不包含 RViz 等图形工具"
echo "如果需要完整版本，请运行 install_ros2_foxy.sh"
echo ""

