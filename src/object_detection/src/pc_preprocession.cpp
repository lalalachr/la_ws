#include "object_detection/pc_preprocession.h"
#include <sys/stat.h>  // 用于创建目录
#include <pcl/filters/voxel_grid.h>  // 体素滤波
#include <pcl/segmentation/sac_segmentation.h>  // 地面分割
#include <pcl/filters/extract_indices.h>  // 提取索引
#include <pcl/filters/crop_box.h>  // 车身滤除
#include <pcl/filters/statistical_outlier_removal.h>  // 孤立点过滤

using namespace std;

boost::shared_ptr<Preprocession<rslidar_ros::Point>> pc_preprocession;  // 使用 rslidar_ros::Point

template<typename PointT> inline
Preprocession<PointT>::Preprocession(ros::NodeHandle *nh): node_handle_(*nh)
{
    load_params(node_handle_);

    // 同步四个雷达话题
    pc_front_ = new message_filters::Subscriber<sensor_msgs::PointCloud2>(node_handle_, parent_pc_topic_, 10);
    pc_rear_ = new message_filters::Subscriber<sensor_msgs::PointCloud2>(node_handle_, rear_pc_topic_, 10);
    pc_left_ = new message_filters::Subscriber<sensor_msgs::PointCloud2>(node_handle_, left_pc_topic_, 10);
    pc_right_ = new message_filters::Subscriber<sensor_msgs::PointCloud2>(node_handle_, right_pc_topic_, 10);

    sync_ = new message_filters::Synchronizer<MySyncPolicy>(MySyncPolicy(10), *pc_front_, *pc_rear_, *pc_left_, *pc_right_);
    sync_->registerCallback(boost::bind(&Preprocession::callback, this, _1, _2, _3, _4));

    // 发布融合点云
    pub_merged_cloud_ = node_handle_.advertise<sensor_msgs::PointCloud2>("/merged_cloud", 100, true);
}

template<typename PointT> inline
void Preprocession<PointT>::load_params(ros::NodeHandle& node_handle_)
{
    node_handle_.getParam("topics/parent_pc_topic", parent_pc_topic_);
    node_handle_.getParam("topics/rear_pc_topic", rear_pc_topic_);
    node_handle_.getParam("topics/left_pc_topic", left_pc_topic_);
    node_handle_.getParam("topics/right_pc_topic", right_pc_topic_);
    node_handle_.getParam("topics/frame_id", frame_id_);
    node_handle_.getParam("output_dir", output_dir_);

    // 加载后雷达转换矩阵
    node_handle_.getParam("cpc_to_ppc_rear/x", cpc_to_ppc_rear_.x);
    node_handle_.getParam("cpc_to_ppc_rear/y", cpc_to_ppc_rear_.y);
    node_handle_.getParam("cpc_to_ppc_rear/z", cpc_to_ppc_rear_.z);
    node_handle_.getParam("cpc_to_ppc_rear/roll", cpc_to_ppc_rear_.roll);
    node_handle_.getParam("cpc_to_ppc_rear/pitch", cpc_to_ppc_rear_.pitch);
    node_handle_.getParam("cpc_to_ppc_rear/yaw", cpc_to_ppc_rear_.yaw);

    // 加载左雷达转换矩阵
    node_handle_.getParam("cpc_to_ppc_left/x", cpc_to_ppc_left_.x);
    node_handle_.getParam("cpc_to_ppc_left/y", cpc_to_ppc_left_.y);
    node_handle_.getParam("cpc_to_ppc_left/z", cpc_to_ppc_left_.z);
    node_handle_.getParam("cpc_to_ppc_left/roll", cpc_to_ppc_left_.roll);
    node_handle_.getParam("cpc_to_ppc_left/pitch", cpc_to_ppc_left_.pitch);
    node_handle_.getParam("cpc_to_ppc_left/yaw", cpc_to_ppc_left_.yaw);

    // 加载右雷达转换矩阵
    node_handle_.getParam("cpc_to_ppc_right/x", cpc_to_ppc_right_.x);
    node_handle_.getParam("cpc_to_ppc_right/y", cpc_to_ppc_right_.y);
    node_handle_.getParam("cpc_to_ppc_right/z", cpc_to_ppc_right_.z);
    node_handle_.getParam("cpc_to_ppc_right/roll", cpc_to_ppc_right_.roll);
    node_handle_.getParam("cpc_to_ppc_right/pitch", cpc_to_ppc_right_.pitch);
    node_handle_.getParam("cpc_to_ppc_right/yaw", cpc_to_ppc_right_.yaw);

    // 加载地面分割和滤波参数
    node_handle_.getParam("plane_distance_threshold", plane_distance_threshold_);
    node_handle_.getParam("voxel_leaf_size", voxel_leaf_size_);

    // 加载内边界（车身滤除）
    node_handle_.getParam("internal_bounds/x_min", x_min_);
    node_handle_.getParam("internal_bounds/x_max", x_max_);
    node_handle_.getParam("internal_bounds/y_min", y_min_);
    node_handle_.getParam("internal_bounds/y_max", y_max_);
    node_handle_.getParam("internal_bounds/z_min", z_min_);
    node_handle_.getParam("internal_bounds/z_max", z_max_);

    // 加载保存标志
    node_handle_.getParam("save_flag", save_flag_);

    // 日志输出参数
    ROS_INFO("parent_pc_topic: %s", parent_pc_topic_.c_str());
    ROS_INFO("rear_pc_topic: %s", rear_pc_topic_.c_str());
    ROS_INFO("left_pc_topic: %s", left_pc_topic_.c_str());
    ROS_INFO("right_pc_topic: %s", right_pc_topic_.c_str());
    ROS_INFO("frame_id: %s", frame_id_.c_str());
    ROS_INFO("output_dir: %s", output_dir_.c_str());
    ROS_INFO("plane_distance_threshold: %f", plane_distance_threshold_);
    ROS_INFO("voxel_leaf_size: %f", voxel_leaf_size_);
    ROS_INFO("internal_bounds: x[%f~%f], y[%f~%f], z[%f~%f]", x_min_, x_max_, y_min_, y_max_, z_min_, z_max_);
    ROS_INFO("save_flag: %s", save_flag_ ? "true" : "false");
}

template<typename PointT> inline
void Preprocession<PointT>::loadTransParams(Eigen::Isometry3d& T, const ParamTf& trans_params)
{
    Eigen::Translation3d translation(trans_params.x, trans_params.y, trans_params.z);
    Eigen::AngleAxisd rollAngle(trans_params.roll, Eigen::Vector3d::UnitX());
    Eigen::AngleAxisd pitchAngle(trans_params.pitch, Eigen::Vector3d::UnitY());
    Eigen::AngleAxisd yawAngle(trans_params.yaw, Eigen::Vector3d::UnitZ());
    T = translation * yawAngle * pitchAngle * rollAngle;
}

template<typename PointT> inline
void Preprocession<PointT>::callback(const sensor_msgs::PointCloud2::ConstPtr& front_msg,
                                     const sensor_msgs::PointCloud2::ConstPtr& rear_msg,
                                     const sensor_msgs::PointCloud2::ConstPtr& left_msg,
                                     const sensor_msgs::PointCloud2::ConstPtr& right_msg)
{
    // 开始时间测量
    ros::Time start_time = ros::Time::now();

    // 转换到 PCL 格式
    typename pcl::PointCloud<PointT>::Ptr front_cloud(new pcl::PointCloud<PointT>);
    typename pcl::PointCloud<PointT>::Ptr rear_cloud(new pcl::PointCloud<PointT>);
    typename pcl::PointCloud<PointT>::Ptr left_cloud(new pcl::PointCloud<PointT>);
    typename pcl::PointCloud<PointT>::Ptr right_cloud(new pcl::PointCloud<PointT>);

    pcl::fromROSMsg(*front_msg, *front_cloud);
    pcl::fromROSMsg(*rear_msg, *rear_cloud);
    pcl::fromROSMsg(*left_msg, *left_cloud);
    pcl::fromROSMsg(*right_msg, *right_cloud);

    // 保存前后左右的 PCD
    if (save_flag_) {
        // 创建输出目录
        if (access(output_dir_.c_str(), F_OK) == -1) {
            if (mkdir(output_dir_.c_str(), 0755) == -1) {
                ROS_ERROR_STREAM("Failed to create output directory: " << output_dir_);
                return;
            }
            ROS_INFO_STREAM("Created output directory: " << output_dir_);
        }

        std::string front_path = output_dir_ + "/front.pcd";
        std::string rear_path = output_dir_ + "/rear.pcd";
        std::string left_path = output_dir_ + "/left.pcd";
        std::string right_path = output_dir_ + "/right.pcd";

        pcl::io::savePCDFileASCII(front_path, *front_cloud);
        pcl::io::savePCDFileASCII(rear_path, *rear_cloud);
        pcl::io::savePCDFileASCII(left_path, *left_cloud);
        pcl::io::savePCDFileASCII(right_path, *right_cloud);
        ROS_INFO("Saved individual PCD files: front, rear, left, right.");
    }

    // 转换后、左、右点云到前坐标系
    typename pcl::PointCloud<PointT>::Ptr transformed_rear(new pcl::PointCloud<PointT>);
    typename pcl::PointCloud<PointT>::Ptr transformed_left(new pcl::PointCloud<PointT>);
    typename pcl::PointCloud<PointT>::Ptr transformed_right(new pcl::PointCloud<PointT>);

    Eigen::Isometry3d T_rear, T_left, T_right;
    loadTransParams(T_rear, cpc_to_ppc_rear_);
    loadTransParams(T_left, cpc_to_ppc_left_);
    loadTransParams(T_right, cpc_to_ppc_right_);

    pcl::transformPointCloud(*rear_cloud, *transformed_rear, T_rear.matrix().cast<float>());
    pcl::transformPointCloud(*left_cloud, *transformed_left, T_left.matrix().cast<float>());
    pcl::transformPointCloud(*right_cloud, *transformed_right, T_right.matrix().cast<float>());

    // 合并点云
    typename pcl::PointCloud<PointT>::Ptr merged_cloud(new pcl::PointCloud<PointT>);
    *merged_cloud += *front_cloud;
    *merged_cloud += *transformed_rear;
    *merged_cloud += *transformed_left;
    *merged_cloud += *transformed_right;

    // 保存刚融合后的 PCD
    if (save_flag_) {
        std::string merged_raw_path = output_dir_ + "/merged_raw.pcd";
        if (pcl::io::savePCDFileASCII(merged_raw_path, *merged_cloud) == 0) {
            ROS_INFO("Saved merged raw PCD: %s", merged_raw_path.c_str());
        } else {
            ROS_ERROR("Failed to save merged raw PCD.");
        }
    }

    // 体素滤波（在地面分割前）
    typename pcl::PointCloud<PointT>::Ptr voxel_filtered_cloud(new pcl::PointCloud<PointT>);
    pcl::VoxelGrid<PointT> voxel_grid;
    voxel_grid.setInputCloud(merged_cloud);
    voxel_grid.setLeafSize(voxel_leaf_size_, voxel_leaf_size_, voxel_leaf_size_);
    voxel_grid.filter(*voxel_filtered_cloud);
    ROS_INFO("Voxel filtered: original %lu -> filtered %lu", merged_cloud->points.size(), voxel_filtered_cloud->points.size());

    // 地面分割
    typename pcl::PointCloud<PointT>::Ptr non_ground_cloud(new pcl::PointCloud<PointT>);
    pcl::SACSegmentation<PointT> seg;
    seg.setOptimizeCoefficients(true);
    seg.setModelType(pcl::SACMODEL_PLANE);
    seg.setMethodType(pcl::SAC_RANSAC);
    seg.setMaxIterations(2000);  // 增加迭代次数以提高精度
    seg.setDistanceThreshold(plane_distance_threshold_);

    pcl::ModelCoefficients::Ptr coefficients(new pcl::ModelCoefficients);
    pcl::PointIndices::Ptr inliers(new pcl::PointIndices);
    seg.setInputCloud(voxel_filtered_cloud);  // 使用滤波后的点云进行分割
    seg.segment(*inliers, *coefficients);

    if (inliers->indices.empty()) {
        ROS_WARN("Could not estimate a planar model for the given dataset.");
        *non_ground_cloud = *voxel_filtered_cloud;  // 如果失败，使用滤波后点云
    } else {
        pcl::ExtractIndices<PointT> extract;
        extract.setInputCloud(voxel_filtered_cloud);
        extract.setIndices(inliers);
        extract.setNegative(true);  // 提取非地面点
        extract.filter(*non_ground_cloud);
        ROS_INFO("Removed ground points: original %lu -> non-ground %lu", voxel_filtered_cloud->points.size(), non_ground_cloud->points.size());
    }

    // 保存地面分割后的 PCD
    if (save_flag_) {
        std::string after_ground_path = output_dir_ + "/after_ground.pcd";
        if (pcl::io::savePCDFileASCII(after_ground_path, *non_ground_cloud) == 0) {
            ROS_INFO("Saved after ground PCD: %s", after_ground_path.c_str());
        } else {
            ROS_ERROR("Failed to save after ground PCD.");
        }
    }

    // 车身点云滤除
    typename pcl::PointCloud<PointT>::Ptr body_filtered_cloud(new pcl::PointCloud<PointT>);
    pcl::CropBox<PointT> crop_box;
    crop_box.setInputCloud(non_ground_cloud);
    crop_box.setMin(Eigen::Vector4f(x_min_, y_min_, z_min_, 1.0));
    crop_box.setMax(Eigen::Vector4f(x_max_, y_max_, z_max_, 1.0));
    crop_box.setNegative(true);  // 滤除框内的点
    crop_box.filter(*body_filtered_cloud);
    ROS_INFO("Filtered body points: original %lu -> filtered %lu", non_ground_cloud->points.size(), body_filtered_cloud->points.size());

    // 保存自身点云滤除后的 PCD
    if (save_flag_) {
        std::string after_body_filter_path = output_dir_ + "/after_body_filter.pcd";
        if (pcl::io::savePCDFileASCII(after_body_filter_path, *body_filtered_cloud) == 0) {
            ROS_INFO("Saved after body filter PCD: %s", after_body_filter_path.c_str());
        } else {
            ROS_ERROR("Failed to save after body filter PCD.");
        }
    }

    // 孤立点过滤
    typename pcl::PointCloud<PointT>::Ptr final_cloud(new pcl::PointCloud<PointT>);
    pcl::StatisticalOutlierRemoval<PointT> sor;
    sor.setInputCloud(body_filtered_cloud);
    sor.setMeanK(50);
    sor.setStddevMulThresh(1.0);
    sor.filter(*final_cloud);
    ROS_INFO("Removed outliers: original %lu -> final %lu", body_filtered_cloud->points.size(), final_cloud->points.size());

    // 保存最终滤波后的 PCD
    if (save_flag_) {
        std::string merged_final_path = output_dir_ + "/merged_final.pcd";
        if (pcl::io::savePCDFileASCII(merged_final_path, *final_cloud) == 0) {
            ROS_INFO("Saved merged final PCD: %s", merged_final_path.c_str());
        } else {
            ROS_ERROR("Failed to save merged final PCD.");
        }
    }

    // 发布最终点云
    sensor_msgs::PointCloud2 final_msg;
    pcl::toROSMsg(*final_cloud, final_msg);
    final_msg.header.stamp = front_msg->header.stamp;
    final_msg.header.frame_id = frame_id_;
    if (frame_id_.empty()) {
        ROS_ERROR("frame_id is empty! Check config.yaml.");
    } else {
        pub_merged_cloud_.publish(final_msg);
        ROS_INFO("Published final merged cloud to /merged_cloud with frame_id: %s", frame_id_.c_str());
    }

    // 结束时间测量并输出
    ros::Time end_time = ros::Time::now();
    ros::Duration duration = end_time - start_time;
    ROS_INFO("Preprocessing time (from receive to publish): %f seconds", duration.toSec());
}

int main(int argc, char** argv)
{
    ros::init(argc, argv, "Preprocession");
    ros::NodeHandle nh;
    ros::NodeHandle pnh("~");

    pc_preprocession.reset(new Preprocession<rslidar_ros::Point>(&pnh));  // 使用 rslidar_ros::Point

    ros::spin();

    return 0;
}