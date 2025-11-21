#include "object_detection/pc_preprocession.h"
#include <sys/stat.h>  // 用于创建目录

using namespace std;

boost::shared_ptr<Preprocession<pcl::PointXYZI>> pc_preprocession;  // 改为 PointXYZI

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

    ROS_INFO("Loaded parameters: parent_topic=%s, rear_topic=%s, left_topic=%s, right_topic=%s, output_dir=%s, frame_id=%s",
             parent_pc_topic_.c_str(), rear_pc_topic_.c_str(), left_pc_topic_.c_str(), right_pc_topic_.c_str(), output_dir_.c_str(), frame_id_.c_str());

    // 创建输出目录（如果不存在）
    struct stat st;
    if (stat(output_dir_.c_str(), &st) == -1) {
        mkdir(output_dir_.c_str(), 0777);
    }
}

template<typename PointT> inline
void Preprocession<PointT>::loadTransParams(Eigen::Isometry3d& T, const ParamTf& trans_params)
{
    Eigen::Translation3d translation(trans_params.x, trans_params.y, trans_params.z);
    Eigen::AngleAxisd rollAngle(trans_params.roll, Eigen::Vector3d::UnitX());
    Eigen::AngleAxisd pitchAngle(trans_params.pitch, Eigen::Vector3d::UnitY());
    Eigen::AngleAxisd yawAngle(trans_params.yaw, Eigen::Vector3d::UnitZ());
    Eigen::Quaterniond q = yawAngle * pitchAngle * rollAngle;
    T = translation * q;
}

template<typename PointT> inline
void Preprocession<PointT>::callback(const sensor_msgs::PointCloud2::ConstPtr& front_msg,
                                     const sensor_msgs::PointCloud2::ConstPtr& rear_msg,
                                     const sensor_msgs::PointCloud2::ConstPtr& left_msg,
                                     const sensor_msgs::PointCloud2::ConstPtr& right_msg)
{
    // 添加 typename
    typename pcl::PointCloud<PointT>::Ptr front_cloud(new pcl::PointCloud<PointT>);
    typename pcl::PointCloud<PointT>::Ptr rear_cloud(new pcl::PointCloud<PointT>);
    typename pcl::PointCloud<PointT>::Ptr left_cloud(new pcl::PointCloud<PointT>);
    typename pcl::PointCloud<PointT>::Ptr right_cloud(new pcl::PointCloud<PointT>);

    pcl::fromROSMsg(*front_msg, *front_cloud);
    pcl::fromROSMsg(*rear_msg, *rear_cloud);
    pcl::fromROSMsg(*left_msg, *left_cloud);
    pcl::fromROSMsg(*right_msg, *right_cloud);

    // 保存原始点云 PCD (覆盖最新文件)
    std::string front_path = output_dir_ + "/front.pcd";
    std::string rear_path = output_dir_ + "/rear.pcd";
    std::string left_path = output_dir_ + "/left.pcd";
    std::string right_path = output_dir_ + "/right.pcd";
    std::string merged_path = output_dir_ + "/merged.pcd";

    if (pcl::io::savePCDFileASCII(front_path, *front_cloud) == 0) {
        ROS_INFO("Saved front PCD: %s", front_path.c_str());
    } else {
        ROS_ERROR("Failed to save front PCD.");
    }
    if (pcl::io::savePCDFileASCII(rear_path, *rear_cloud) == 0) {
        ROS_INFO("Saved rear PCD: %s", rear_path.c_str());
    } else {
        ROS_ERROR("Failed to save rear PCD.");
    }
    if (pcl::io::savePCDFileASCII(left_path, *left_cloud) == 0) {
        ROS_INFO("Saved left PCD: %s", left_path.c_str());
    } else {
        ROS_ERROR("Failed to save left PCD.");
    }
    if (pcl::io::savePCDFileASCII(right_path, *right_cloud) == 0) {
        ROS_INFO("Saved right PCD: %s", right_path.c_str());
    } else {
        ROS_ERROR("Failed to save right PCD.");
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

    // 保存合并 PCD (覆盖最新文件)
    if (pcl::io::savePCDFileASCII(merged_path, *merged_cloud) == 0) {
        ROS_INFO("Saved merged PCD: %s", merged_path.c_str());
    } else {
        ROS_ERROR("Failed to save merged PCD.");
    }

    // 发布融合点云
    sensor_msgs::PointCloud2 merged_msg;
    pcl::toROSMsg(*merged_cloud, merged_msg);
    merged_msg.header.stamp = front_msg->header.stamp;  // 使用前雷达时间戳
    merged_msg.header.frame_id = frame_id_;  // 使用配置的frame_id
    if (frame_id_.empty()) {
        ROS_ERROR("frame_id is empty! Check config.yaml.");
    } else {
        pub_merged_cloud_.publish(merged_msg);
        ROS_INFO("Published merged cloud to /merged_cloud with frame_id: %s", frame_id_.c_str());
    }
}

int main(int argc, char** argv)
{
    ros::init(argc, argv, "Preprocession");
    ros::NodeHandle nh;
    ros::NodeHandle pnh("~");

    pc_preprocession.reset(new Preprocession<pcl::PointXYZI>(&pnh));  // 改为 PointXYZI

    ros::spin();

    return 0;
}