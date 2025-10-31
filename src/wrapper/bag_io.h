//
// Created by xiang on 23-12-14.
//

#ifndef LIGHTNING_BAG_IO_H
#define LIGHTNING_BAG_IO_H

#include <functional>
#include <map>
#include <string>

#include <nav_msgs/Odometry.h>
#include <rosbag/bag.h>
#include <rosbag/view.h>
#include <sensor_msgs/Imu.h>
#include <sensor_msgs/LaserScan.h>
#include <sensor_msgs/PointCloud2.h>

#ifdef USE_LIVOX
#include "livox_ros_driver/CustomMsg.h"
#endif

#include "common/imu.h"
#include "common/odom.h"
#include "common/point_def.h"
#include "core/lightning_math.hpp"
#include "io/dataset_type.h"
#include "wrapper/ros_utils.h"

namespace lightning {

/**
 * ROSBAG IO for ROS 1
 * 指定一个包名，添加一些回调函数，就可以顺序遍历这个包
 */
class RosbagIO {
   public:
    explicit RosbagIO(std::string bag_file, DatasetType dataset_type = DatasetType::NCLT)
        : bag_file_(std::move(bag_file)) {
        /// handle ctrl-c
        signal(SIGINT, lightning::debug::SigHandle);
    }

    /// 一些方便直接使用的topics, messages
    using Scan2DHandle = std::function<bool(sensor_msgs::LaserScanConstPtr)>;
    using PointCloud2Handle = std::function<bool(sensor_msgs::PointCloud2ConstPtr)>;
#ifdef USE_LIVOX
    using LivoxCloud2Handle = std::function<bool(livox_ros_driver::CustomMsgConstPtr)>;
#endif
    using FullPointCloudHandle = std::function<bool(FullCloudPtr)>;
    using ImuHandle = std::function<bool(IMUPtr)>;
    using OdomHandle = std::function<bool(const OdomPtr &)>;

    /**
     * 遍历文件内容，调用回调函数
     * @param sleep_usec 每调用一个回调后的等待时间
     */
    void Go(int sleep_usec = 0);

    /// point cloud 2 处理
    RosbagIO &AddPointCloud2Handle(const std::string &topic_name, PointCloud2Handle f) {
        cloud2_handles_[topic_name] = f;
        topics_.push_back(topic_name);
        return *this;
    }

#ifdef USE_LIVOX
    /// livox 处理
    RosbagIO &AddLivoxCloudHandle(const std::string &topic_name, LivoxCloud2Handle f) {
        livox_handles_[topic_name] = f;
        topics_.push_back(topic_name);
        return *this;
    }
#endif

    /// IMU 处理
    RosbagIO &AddImuHandle(const std::string &topic_name, ImuHandle f) {
        imu_handles_[topic_name] = f;
        topics_.push_back(topic_name);
        return *this;
    }

    /// odom 处理
    RosbagIO &AddOdomHandle(const std::string &topic_name, OdomHandle f) {
        odom_handles_[topic_name] = f;
        topics_.push_back(topic_name);
        return *this;
    }

    /// 清除现有的处理函数
    void CleanProcessFunc() {
        cloud2_handles_.clear();
#ifdef USE_LIVOX
        livox_handles_.clear();
#endif
        imu_handles_.clear();
        odom_handles_.clear();
        topics_.clear();
    }

   private:
    std::map<std::string, PointCloud2Handle> cloud2_handles_;
#ifdef USE_LIVOX
    std::map<std::string, LivoxCloud2Handle> livox_handles_;
#endif
    std::map<std::string, ImuHandle> imu_handles_;
    std::map<std::string, OdomHandle> odom_handles_;

    std::vector<std::string> topics_;
    std::string bag_file_;
    DatasetType dataset_type_ = DatasetType::NCLT;
};
}  // namespace lightning

#endif  // SLAM_ROS_BAG_IO_H
