//
// Created by xiang on 25-9-12.
//

#include "core/system/loc_system.h"
#include "core/localization/localization.h"
#include "io/yaml_io.h"
#include "wrapper/ros_utils.h"
#include "utils/timer.h"

#include <tf/transform_datatypes.h>

namespace lightning {

LocSystem::LocSystem(LocSystem::Options options) : options_(options) {
    /// handle ctrl-c
    signal(SIGINT, lightning::debug::SigHandle);
}

LocSystem::~LocSystem() { loc_->Finish(); }

bool LocSystem::Init(const std::string &yaml_path) {
    loc::Localization::Options opt;
    opt.online_mode_ = true;
    loc_ = std::make_shared<loc::Localization>(opt);

    YAML_IO yaml(yaml_path);

    std::string map_path = yaml.GetValue<std::string>("system", "map_path");

    LOG(INFO) << "online mode, creating ROS 1 node ... ";

    /// subscribers
    imu_topic_ = yaml.GetValue<std::string>("common", "imu_topic");
    cloud_topic_ = yaml.GetValue<std::string>("common", "lidar_topic");
    livox_topic_ = yaml.GetValue<std::string>("common", "livox_lidar_topic");

    // ROS 1 订阅
    imu_sub_ = nh_.subscribe<sensor_msgs::Imu>(
        imu_topic_, 100, 
        [this](const sensor_msgs::ImuConstPtr& msg) {
            IMUPtr imu = std::make_shared<IMU>();
            imu->timestamp = ToSec(msg->header.stamp);
            imu->linear_acceleration =
                Vec3d(msg->linear_acceleration.x, msg->linear_acceleration.y, msg->linear_acceleration.z);
            imu->angular_velocity = Vec3d(msg->angular_velocity.x, msg->angular_velocity.y, msg->angular_velocity.z);

            ProcessIMU(imu);
        });

    cloud_sub_ = nh_.subscribe<sensor_msgs::PointCloud2>(
        cloud_topic_, 10, 
        [this](const sensor_msgs::PointCloud2ConstPtr& cloud) {
            Timer::Evaluate([&]() { ProcessLidar(cloud); }, "Proc Lidar", true);
        });

#ifdef USE_LIVOX
    livox_sub_ = nh_.subscribe<livox_ros_driver::CustomMsg>(
        livox_topic_, 10, 
        [this](const livox_ros_driver::CustomMsgConstPtr& cloud) {
            Timer::Evaluate([&]() { ProcessLidar(cloud); }, "Proc Lidar", true);
        });
#endif

    if (options_.pub_tf_) {
        tf_broadcaster_ = std::make_shared<tf::TransformBroadcaster>();
        loc_->SetTFCallback(
            [this](const geometry_msgs::TransformStamped &pose_msg) {
                // ROS 1 TF 广播
                tf::Transform transform;
                transform.setOrigin(tf::Vector3(
                    pose_msg.transform.translation.x,
                    pose_msg.transform.translation.y,
                    pose_msg.transform.translation.z));
                transform.setRotation(tf::Quaternion(
                    pose_msg.transform.rotation.x,
                    pose_msg.transform.rotation.y,
                    pose_msg.transform.rotation.z,
                    pose_msg.transform.rotation.w));
                
                tf_broadcaster_->sendTransform(tf::StampedTransform(
                    transform,
                    ros::Time(pose_msg.header.stamp.sec, pose_msg.header.stamp.nsec),
                    pose_msg.header.frame_id,
                    pose_msg.child_frame_id));
            });
    }

    bool ret = loc_->Init(yaml_path, map_path);
    if (ret) {
        LOG(INFO) << "online loc node has been created.";
    }

    return ret;
}

void LocSystem::SetInitPose(const SE3 &pose) {
    LOG(INFO) << "set init pose: " << pose.translation().transpose() << ", "
              << pose.unit_quaternion().coeffs().transpose();

    loc_->SetExternalPose(pose.unit_quaternion(), pose.translation());
    loc_started_ = true;
}

void LocSystem::ProcessIMU(const IMUPtr &imu) {
    if (loc_started_) {
        loc_->ProcessIMUMsg(imu);
    }
}

void LocSystem::ProcessLidar(const sensor_msgs::PointCloud2ConstPtr &cloud) {
    if (loc_started_) {
        loc_->ProcessLidarMsg(cloud);
    }
}

#ifdef USE_LIVOX
void LocSystem::ProcessLidar(const livox_ros_driver::CustomMsgConstPtr &cloud) {
    if (loc_started_) {
        loc_->ProcessLivoxLidarMsg(cloud);
    }
}
#endif  // USE_LIVOX

void LocSystem::Spin() {
    ros::spin();
}

}  // namespace lightning
