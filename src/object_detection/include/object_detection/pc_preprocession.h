#ifndef PREPROCESSION_H
#define PREPROCESSION_H

#define PCL_NO_PRECOMPILE

#include <ros/ros.h>
#include <sensor_msgs/PointCloud2.h>
#include <Eigen/Dense>
#include <Eigen/Core>
#include <Eigen/Geometry>
#include <pcl/common/common.h>
#include <pcl/common/transforms.h>
#include <pcl_ros/point_cloud.h>
#include <pcl/point_types.h>
#include <pcl_conversions/pcl_conversions.h>
#include <pcl/io/pcd_io.h>

#include <message_filters/subscriber.h>
#include <message_filters/time_synchronizer.h>
#include <message_filters/synchronizer.h>
#include <message_filters/sync_policies/approximate_time.h>

#include <vector>
#include <string>

namespace rslidar_ros {
    struct EIGEN_ALIGN16 Point {
        PCL_ADD_POINT4D;
        float intensity;
        double timestamp;
        uint16_t ring;
        EIGEN_MAKE_ALIGNED_OPERATOR_NEW
    };
}  // namespace rslidar_ros
POINT_CLOUD_REGISTER_POINT_STRUCT(rslidar_ros::Point,
                                  (float, x, x)
                                  (float, y, y)
                                  (float, z, z)
                                  (float, intensity, intensity)
                                  (double, timestamp, timestamp)
                                  (uint16_t, ring, ring))

typedef rslidar_ros::Point PointT;

typedef struct ParamTf  ///< The Point transform parameter  
{
    float x = 0.0f;      ///< unit, m
    float y = 0.0f;      ///< unit, m
    float z = 0.0f;      ///< unit, m
    float roll = 0.0f;   ///< unit, radian
    float pitch = 0.0f;  ///< unit, radian
    float yaw = 0.0f;    ///< unit, radian
} ParamTf;

typedef message_filters::sync_policies::ApproximateTime<sensor_msgs::PointCloud2, sensor_msgs::PointCloud2, sensor_msgs::PointCloud2, sensor_msgs::PointCloud2> MySyncPolicy;

template <typename PointT>
class Preprocession {
public:
    explicit Preprocession(ros::NodeHandle *nh);
    ~Preprocession() {}

private:
    ros::NodeHandle node_handle_;

    std::string parent_pc_topic_;
    std::string rear_pc_topic_;
    std::string left_pc_topic_;
    std::string right_pc_topic_;
    std::string frame_id_;
    std::string output_dir_;  // PCD 保存目录

    ParamTf cpc_to_ppc_rear_;
    ParamTf cpc_to_ppc_left_;
    ParamTf cpc_to_ppc_right_;

    // 新增：地面分割和滤波参数
    float plane_distance_threshold_;
    float voxel_leaf_size_;

    // 新增：内边界（车身滤除）
    float x_min_;
    float x_max_;
    float y_min_;
    float y_max_;
    float z_min_;
    float z_max_;

    // 新增：保存标志
    bool save_flag_;

    message_filters::Subscriber<sensor_msgs::PointCloud2>* pc_front_;  // 前
    message_filters::Subscriber<sensor_msgs::PointCloud2>* pc_rear_;   // 后
    message_filters::Subscriber<sensor_msgs::PointCloud2>* pc_left_;   // 左
    message_filters::Subscriber<sensor_msgs::PointCloud2>* pc_right_;  // 右
    message_filters::Synchronizer<MySyncPolicy>* sync_;

    ros::Publisher pub_merged_cloud_;  // 发布融合点云

    void load_params(ros::NodeHandle& node_handle_);
    void callback(const sensor_msgs::PointCloud2::ConstPtr& front_msg,
                  const sensor_msgs::PointCloud2::ConstPtr& rear_msg,
                  const sensor_msgs::PointCloud2::ConstPtr& left_msg,
                  const sensor_msgs::PointCloud2::ConstPtr& right_msg);
    void loadTransParams(Eigen::Isometry3d& T, const ParamTf& trans_params);
};

#endif