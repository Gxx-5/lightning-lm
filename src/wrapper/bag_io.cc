//
// Created by xiang on 23-12-14.
//

#include "bag_io.h"

#include <glog/logging.h>

namespace lightning {

void RosbagIO::Go(int sleep_usec) {
    try {
        rosbag::Bag bag;
        bag.open(bag_file_, rosbag::bagmode::Read);
        
        rosbag::View view(bag, rosbag::TopicQuery(topics_));
        
        LOG(INFO) << "Processing bag: " << bag_file_;
        LOG(INFO) << "Messages: " << view.size();
        
        for (const rosbag::MessageInstance& m : view) {
            // 处理 PointCloud2
            if (cloud2_handles_.count(m.getTopic())) {
                sensor_msgs::PointCloud2ConstPtr cloud = m.instantiate<sensor_msgs::PointCloud2>();
                if (cloud) {
                    cloud2_handles_[m.getTopic()](cloud);
                }
            }
            
#ifdef USE_LIVOX
            // 处理 Livox
            if (livox_handles_.count(m.getTopic())) {
                livox_ros_driver::CustomMsgConstPtr livox = m.instantiate<livox_ros_driver::CustomMsg>();
                if (livox) {
                    livox_handles_[m.getTopic()](livox);
                }
            }
#endif
            
            // 处理 IMU
            if (imu_handles_.count(m.getTopic())) {
                sensor_msgs::ImuConstPtr imu_msg = m.instantiate<sensor_msgs::Imu>();
                if (imu_msg) {
                    // 转换为内部 IMU 类型
                    IMUPtr imu = std::make_shared<IMU>();
                    imu->timestamp = ToSec(imu_msg->header.stamp);
                    imu->linear_acceleration = Vec3d(
                        imu_msg->linear_acceleration.x,
                        imu_msg->linear_acceleration.y,
                        imu_msg->linear_acceleration.z
                    );
                    imu->angular_velocity = Vec3d(
                        imu_msg->angular_velocity.x,
                        imu_msg->angular_velocity.y,
                        imu_msg->angular_velocity.z
                    );
                    
                    imu_handles_[m.getTopic()](imu);
                }
            }
            
            // 处理 Odometry
            if (odom_handles_.count(m.getTopic())) {
                nav_msgs::OdometryConstPtr odom_msg = m.instantiate<nav_msgs::Odometry>();
                if (odom_msg) {
                    // 转换为内部 Odom 类型
                    OdomPtr odom = std::make_shared<Odom>();
                    odom->timestamp_ = ToSec(odom_msg->header.stamp);
                    odom->pose = SE3(
                        Quatd(odom_msg->pose.pose.orientation.w,
                              odom_msg->pose.pose.orientation.x,
                              odom_msg->pose.pose.orientation.y,
                              odom_msg->pose.pose.orientation.z),
                        Vec3d(odom_msg->pose.pose.position.x,
                              odom_msg->pose.pose.position.y,
                              odom_msg->pose.pose.position.z)
                    );
                    
                    odom_handles_[m.getTopic()](odom);
                }
            }
            
            if (sleep_usec > 0) {
                usleep(sleep_usec);
            }
            
            if (lightning::debug::flg_exit) {
                bag.close();
                return;
            }
        }
        
        bag.close();
        LOG(INFO) << "bag " << bag_file_ << " finished.";
        
    } catch (rosbag::BagException& e) {
        LOG(ERROR) << "Error opening bag: " << e.what();
    }
}

}  // namespace lightning
