# Lightning-LM ROS 1 版本说明

这是 Lightning-LM 的 ROS 1 Noetic 移植版本。

## 主要改动

本分支 (`ros1-port`) 将原 ROS 2 Foxy/Humble 版本移植到 ROS 1 Noetic。

### 核心修改

1. **包管理系统**: `ament_cmake` → `catkin`
2. **消息系统**: ROS 2 消息类型 → ROS 1 消息类型
3. **Node API**: `rclcpp` → `roscpp`
4. **TF系统**: `tf2_ros` → `tf`
5. **Bag API**: `rosbag2_cpp` → `rosbag`
6. **服务定义**: ROS 2 服务语法 → ROS 1 服务语法

### 修改的文件列表

#### 配置文件
- `package.xml` - 改为 catkin 格式
- `CMakeLists.txt` - 改用 catkin 编译系统

#### 核心代码
- `src/wrapper/ros_utils.h` - 时间戳转换接口
- `src/wrapper/bag_io.{h,cc}` - ROS 1 Bag 读取
- `src/core/system/loc_system.{h,cc}` - 定位系统 Node
- `src/core/system/slam.{h,cc}` - SLAM 系统 Node
- `src/app/run_slam_online.cc` - 在线建图应用
- `src/app/run_loc_online.cc` - 在线定位应用

#### 脚本
- `scripts/install_dep_ros1.sh` - ROS 1 依赖安装脚本

## 环境要求

- **系统**: Ubuntu 20.04
- **ROS 版本**: ROS 1 Noetic
- **编译器**: GCC 9+ (支持 C++17)

## 安装依赖

```bash
# 1. 确保已安装 ROS 1 Noetic
source /opt/ros/noetic/setup.bash

# 2. 安装 Lightning-LM 依赖
cd /path/to/lightning-lm
bash ./scripts/install_dep_ros1.sh
```

## 编译

```bash
# 在 catkin workspace 中编译
cd /path/to/catkin_workspace
catkin_make

# 或使用 catkin build
catkin build lightning
```

## 使用方法

使用方法与 ROS 2 版本基本一致，详见主 [README.md](README.md)。

### 在线建图

```bash
source devel/setup.bash
rosrun lightning run_slam_online --config ./src/lightning-lm/config/default.yaml
```

### 在线定位

```bash
source devel/setup.bash
rosrun lightning run_loc_online --config ./src/lightning-lm/config/default.yaml
```

### 离线处理

离线程序不需要 ROS 初始化，用法与 ROS 2 版本相同：

```bash
./bin/run_slam_offline --config ./config/default.yaml --input_bag your_bag.bag
./bin/run_loc_offline --config ./config/default.yaml --input_bag your_bag.bag
```

## 与 ROS 2 版本的差异

1. **Bag 格式**: 仅支持 ROS 1 bag 格式 (`.bag`)，不支持 ROS 2 的 `.db3` 格式
2. **QoS 设置**: ROS 1 没有 QoS 概念，使用固定的队列大小
3. **命名空间**: ROS 1 使用不同的命名规范
4. **服务调用**: 服务回调函数签名不同

## 已知问题

- Livox 驱动需要使用 ROS 1 版本的 `livox_ros_driver`
- 部分可视化功能可能需要额外调整

## 贡献

欢迎提交 Issue 和 Pull Request！

## 许可证

与主项目相同，请查看主 README。

