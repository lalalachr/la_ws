#include <ros/ros.h>
#include <geometry_msgs/PoseArray.h>
#include <visualization_msgs/MarkerArray.h>
#include <pcl_conversions/pcl_conversions.h>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>
#include <pcl/filters/voxel_grid.h>
#include <pcl/filters/extract_indices.h>
#include <pcl/segmentation/sac_segmentation.h>
#include <pcl/segmentation/extract_clusters.h>
#include <pcl/kdtree/kdtree_flann.h>
#include <pcl/common/centroid.h>
#include <pcl/common/common.h>
#include <pcl/io/pcd_io.h>
#include <livox_ros_driver2/CustomMsg.h>
#include <sensor_msgs/PointCloud2.h>
#include <functional>
#include <deque>

// 定义宏 SAVE_PCD，当为 true 时保存 PCD 文件  
#define SAVE_PCD false//false

// 全局发布者
ros::Publisher raw_cloud_pub;   // 原始点云发布者（可选）
ros::Publisher clustered_cloud_pub; // 聚类点云发布者（可选）
ros::Publisher pose_pub;        // 簇中心坐标发布者
ros::Publisher marker_pub;      // 簇边框发布者

// 全局变量
std::deque<sensor_msgs::PointCloud2> cloud_buffer;  // 统一使用 PointCloud2 缓冲区
int frame_count = 0;
int merge_frame_count;

// 转换函数：将 CustomMsg 转换为 PointCloud2
void convertCustomMsgToPointCloud2(const livox_ros_driver2::CustomMsg& custom_msg, sensor_msgs::PointCloud2& cloud_out) {
    cloud_out.header = custom_msg.header;
    cloud_out.height = 1;
    cloud_out.width = custom_msg.point_num;
    cloud_out.is_dense = false;
    cloud_out.is_bigendian = false;

    sensor_msgs::PointField field_x, field_y, field_z, field_intensity;
    field_x.name = "x"; field_x.offset = 0; field_x.datatype = sensor_msgs::PointField::FLOAT32; field_x.count = 1;
    field_y.name = "y"; field_y.offset = 4; field_y.datatype = sensor_msgs::PointField::FLOAT32; field_y.count = 1;
    field_z.name = "z"; field_z.offset = 8; field_z.datatype = sensor_msgs::PointField::FLOAT32; field_z.count = 1;
    field_intensity.name = "intensity"; field_intensity.offset = 12; field_intensity.datatype = sensor_msgs::PointField::FLOAT32; field_intensity.count = 1;

    cloud_out.fields = {field_x, field_y, field_z, field_intensity};
    cloud_out.point_step = 16;
    cloud_out.row_step = cloud_out.point_step * cloud_out.width;
    cloud_out.data.resize(cloud_out.row_step);

    for (size_t i = 0; i < custom_msg.points.size(); ++i) {
        memcpy(&cloud_out.data[i * cloud_out.point_step + 0], &custom_msg.points[i].x, sizeof(float));
        memcpy(&cloud_out.data[i * cloud_out.point_step + 4], &custom_msg.points[i].y, sizeof(float));
        memcpy(&cloud_out.data[i * cloud_out.point_step + 8], &custom_msg.points[i].z, sizeof(float));
        memcpy(&cloud_out.data[i * cloud_out.point_step + 12], &custom_msg.points[i].reflectivity, sizeof(float));
    }
}

// 合并点云函数
sensor_msgs::PointCloud2 mergePointClouds(const std::deque<sensor_msgs::PointCloud2>& buffer) {
    sensor_msgs::PointCloud2 merged_cloud;
    merged_cloud.header = buffer.front().header;
    merged_cloud.height = 1;
    merged_cloud.is_dense = false;
    merged_cloud.is_bigendian = false;

    size_t total_points = 0;
    for (const auto& msg : buffer) {
        total_points += msg.width;
    }

    merged_cloud.width = total_points;
    merged_cloud.point_step = 16;  // 假设与输入一致
    merged_cloud.row_step = merged_cloud.point_step * merged_cloud.width;
    merged_cloud.data.resize(merged_cloud.row_step);

    sensor_msgs::PointField field_x, field_y, field_z, field_intensity;
    field_x.name = "x"; field_x.offset = 0; field_x.datatype = sensor_msgs::PointField::FLOAT32; field_x.count = 1;
    field_y.name = "y"; field_y.offset = 4; field_y.datatype = sensor_msgs::PointField::FLOAT32; field_y.count = 1;
    field_z.name = "z"; field_z.offset = 8; field_z.datatype = sensor_msgs::PointField::FLOAT32; field_z.count = 1;
    field_intensity.name = "intensity"; field_intensity.offset = 12; field_intensity.datatype = sensor_msgs::PointField::FLOAT32; field_intensity.count = 1;

    merged_cloud.fields = {field_x, field_y, field_z, field_intensity};

    size_t offset = 0;
    for (const auto& msg : buffer) {
        memcpy(&merged_cloud.data[offset], &msg.data[0], msg.row_step);
        offset += msg.row_step;
    }

    return merged_cloud;
}

// 处理点云的函数（包括滤波、分割、聚类等）
void processPointCloud(const sensor_msgs::PointCloud2::ConstPtr& cloud_msg,
                       const std::string& output_dir, float voxel_leaf_size, float plane_distance_threshold,
                       float cluster_tolerance, int min_cluster_size, int max_cluster_size,
                       float min_length, float max_length, float min_width, float max_width,
                       float min_height, float max_height, float publish_rate, bool publish_raw, bool publish_clustered) {
    // 转换为 PCL 点云
    pcl::PointCloud<pcl::PointXYZI>::Ptr input_cloud(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::fromROSMsg(*cloud_msg, *input_cloud);

    // 体素滤波
    pcl::PointCloud<pcl::PointXYZI>::Ptr filtered_cloud(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::VoxelGrid<pcl::PointXYZI> voxel_filter;
    voxel_filter.setInputCloud(input_cloud);
    voxel_filter.setLeafSize(voxel_leaf_size, voxel_leaf_size, voxel_leaf_size);
    voxel_filter.filter(*filtered_cloud);

    // 地面分割
    pcl::PointCloud<pcl::PointXYZI>::Ptr non_ground_cloud(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::SACSegmentation<pcl::PointXYZI> seg;
    pcl::PointIndices::Ptr inliers(new pcl::PointIndices);
    pcl::ModelCoefficients::Ptr coefficients(new pcl::ModelCoefficients);
    seg.setOptimizeCoefficients(true);
    seg.setModelType(pcl::SACMODEL_PLANE);
    seg.setMethodType(pcl::SAC_RANSAC);
    seg.setMaxIterations(100);
    seg.setDistanceThreshold(plane_distance_threshold);
    seg.setInputCloud(filtered_cloud);
    seg.segment(*inliers, *coefficients);

    if (inliers->indices.size() == 0) {
        ROS_WARN("Could not estimate a planar model for the given dataset.");
        return;
    }

    pcl::ExtractIndices<pcl::PointXYZI> extract;
    extract.setInputCloud(filtered_cloud);
    extract.setIndices(inliers);
    extract.setNegative(true);  // 提取非地面点
    extract.filter(*non_ground_cloud);

    // 欧式聚类
    pcl::search::KdTree<pcl::PointXYZI>::Ptr tree(new pcl::search::KdTree<pcl::PointXYZI>);
    tree->setInputCloud(non_ground_cloud);

    std::vector<pcl::PointIndices> cluster_indices;
    pcl::EuclideanClusterExtraction<pcl::PointXYZI> ec;
    ec.setClusterTolerance(cluster_tolerance);
    ec.setMinClusterSize(min_cluster_size);
    ec.setMaxClusterSize(max_cluster_size);
    ec.setSearchMethod(tree);
    ec.setInputCloud(non_ground_cloud);
    ec.extract(cluster_indices);

    // 处理聚类结果
    geometry_msgs::PoseArray pose_array;
    pose_array.header = cloud_msg->header;
    visualization_msgs::MarkerArray marker_array;

    for (size_t i = 0; i < cluster_indices.size(); ++i) {
        pcl::PointCloud<pcl::PointXYZI>::Ptr cluster_cloud(new pcl::PointCloud<pcl::PointXYZI>);
        for (const auto& idx : cluster_indices[i].indices) {
            cluster_cloud->points.push_back(non_ground_cloud->points[idx]);
        }
        cluster_cloud->width = cluster_cloud->points.size();
        cluster_cloud->height = 1;
        cluster_cloud->is_dense = true;

        // 计算簇的边界框
        pcl::PointXYZI min_pt, max_pt;
        pcl::getMinMax3D(*cluster_cloud, min_pt, max_pt);
        float length = max_pt.x - min_pt.x;
        float width = max_pt.y - min_pt.y;
        float height = max_pt.z - min_pt.z;

        if (length >= min_length && length <= max_length &&
            width >= min_width && width <= max_width &&
            height >= min_height && height <= max_height) {
            // 计算中心
            geometry_msgs::Pose pose;
            pose.position.x = (min_pt.x + max_pt.x) / 2.0;
            pose.position.y = (min_pt.y + max_pt.y) / 2.0;
            pose.position.z = (min_pt.z + max_pt.z) / 2.0;
            pose.orientation.w = 1.0;
            pose_array.poses.push_back(pose);

            // 创建可视化标记
            visualization_msgs::Marker marker;
            marker.header = cloud_msg->header;
            marker.ns = "container";
            marker.id = i;
            marker.type = visualization_msgs::Marker::CUBE;
            marker.action = visualization_msgs::Marker::ADD;
            marker.pose = pose;
            marker.scale.x = length;
            marker.scale.y = width;
            marker.scale.z = height;
            marker.color.a = 0.5;
            marker.color.r = 0.0;
            marker.color.g = 1.0;
            marker.color.b = 0.0;
            marker.lifetime = ros::Duration(0.1);
            marker_array.markers.push_back(marker);
        }
    }

    // 发布结果
    if (publish_raw) {
        raw_cloud_pub.publish(*cloud_msg);
    }
    if (publish_clustered && !cluster_indices.empty()) {
        sensor_msgs::PointCloud2 clustered_msg;
        pcl::toROSMsg(*non_ground_cloud, clustered_msg);
        clustered_msg.header = cloud_msg->header;
        clustered_cloud_pub.publish(clustered_msg);
    }
    if (!pose_array.poses.empty()) {
        pose_pub.publish(pose_array);
    }
    if (!marker_array.markers.empty()) {
        marker_pub.publish(marker_array);
    }

    // 保存 PCD 文件
    if (SAVE_PCD) {
        std::string filename = output_dir + "/cloud_" + std::to_string(frame_count) + ".pcd";
        pcl::io::savePCDFileASCII(filename, *input_cloud);
        ROS_INFO("Saved %s", filename.c_str());
    }

    frame_count++;
}

// CustomMsg callback
void customCallback(const livox_ros_driver2::CustomMsg::ConstPtr& msg,
                    const std::string& output_dir, float voxel_leaf_size, float plane_distance_threshold,
                    float cluster_tolerance, int min_cluster_size, int max_cluster_size,
                    float min_length, float max_length, float min_width, float max_width,
                    float min_height, float max_height, float publish_rate, bool publish_raw, bool publish_clustered) {
    sensor_msgs::PointCloud2 cloud_out;
    convertCustomMsgToPointCloud2(*msg, cloud_out);
    processPointCloud(boost::make_shared<sensor_msgs::PointCloud2>(cloud_out), output_dir, voxel_leaf_size, plane_distance_threshold,
                      cluster_tolerance, min_cluster_size, max_cluster_size, min_length, max_length, min_width, max_width,
                      min_height, max_height, publish_rate, publish_raw, publish_clustered);
}

// PointCloud2 callback
void cloudCallback(const sensor_msgs::PointCloud2::ConstPtr& msg,
                   const std::string& output_dir, float voxel_leaf_size, float plane_distance_threshold,
                   float cluster_tolerance, int min_cluster_size, int max_cluster_size,
                   float min_length, float max_length, float min_width, float max_width,
                   float min_height, float max_height, float publish_rate, bool publish_raw, bool publish_clustered) {
    processPointCloud(msg, output_dir, voxel_leaf_size, plane_distance_threshold,
                      cluster_tolerance, min_cluster_size, max_cluster_size, min_length, max_length, min_width, max_width,
                      min_height, max_height, publish_rate, publish_raw, publish_clustered);
}

int main(int argc, char **argv) {
    ros::init(argc, argv, "container_detect_from_bag");
    ros::NodeHandle nh("~");

    std::string output_dir, topic, input_type;
    int merge_frame_count_param;
    float voxel_leaf_size, plane_distance_threshold, cluster_tolerance;
    int min_cluster_size, max_cluster_size;
    float min_length, max_length, min_width, max_width, min_height, max_height;
    float publish_rate;
    bool publish_raw, publish_clustered;

    nh.param<std::string>("output_dir", output_dir, "/home/lala/data/output");
    nh.param<std::string>("topic", topic, "/livox/lidar_192_168_8_122");
    nh.param<std::string>("input_type", input_type, "custom");  // 新增参数，默认 custom
    nh.param<int>("merge_frame_count", merge_frame_count_param, 30);
    merge_frame_count = merge_frame_count_param;
    nh.param<float>("voxel_leaf_size", voxel_leaf_size, 0.1);
    nh.param<float>("plane_distance_threshold", plane_distance_threshold, 0.5);
    nh.param<float>("cluster_tolerance", cluster_tolerance, 0.5);
    nh.param<int>("min_cluster_size", min_cluster_size, 100);
    nh.param<int>("max_cluster_size", max_cluster_size, 100000);
    nh.param<float>("min_length", min_length, -100.0);
    nh.param<float>("max_length", max_length, 100.0);
    nh.param<float>("min_width", min_width, -100.0);
    nh.param<float>("max_width", max_width, 100.0);
    nh.param<float>("min_height", min_height, -100.0);
    nh.param<float>("max_height", max_height, 100.0);
    nh.param<float>("publish_rate", publish_rate, 10.0);
    nh.param<bool>("publish_raw", publish_raw, true);
    nh.param<bool>("publish_clustered", publish_clustered, true);

    // 日志检查参数
    ROS_INFO("input_type: %s", input_type.c_str());
    ROS_INFO("output_dir: %s", output_dir.c_str());
    ROS_INFO("topic: %s", topic.c_str());
    ROS_INFO("merge_frame_count: %d", merge_frame_count);
    ROS_INFO("publish_rate: %f Hz", publish_rate);
    ROS_INFO("publish_raw: %d", publish_raw);
    ROS_INFO("publish_clustered: %d", publish_clustered);
    ROS_INFO("voxel_leaf_size: %f", voxel_leaf_size);
    ROS_INFO("plane_distance_threshold: %f", plane_distance_threshold);
    ROS_INFO("cluster_tolerance: %f", cluster_tolerance);
    ROS_INFO("min_cluster_size: %d", min_cluster_size);
    ROS_INFO("max_cluster_size: %d", max_cluster_size);
    ROS_INFO("min_length: %f", min_length);
    ROS_INFO("max_length: %f", max_length);
    ROS_INFO("min_width: %f", min_width);
    ROS_INFO("max_width: %f", max_width);
    ROS_INFO("min_height: %f", min_height);
    ROS_INFO("max_height: %f", max_height);

    // 创建输出目录
    if (access(output_dir.c_str(), F_OK) == -1) {
        if (mkdir(output_dir.c_str(), 0755) == -1) {
            ROS_ERROR_STREAM("Failed to create output directory: " << output_dir);
            return 1;
        }
        ROS_INFO_STREAM("Created output directory: " << output_dir);
    }

    // 定义发布者
    raw_cloud_pub = nh.advertise<sensor_msgs::PointCloud2>("/raw_pointcloud", 1);
    clustered_cloud_pub = nh.advertise<sensor_msgs::PointCloud2>("/clustered_pointcloud", 1);
    pose_pub = nh.advertise<geometry_msgs::PoseArray>("/container_poses", 1);
    marker_pub = nh.advertise<visualization_msgs::MarkerArray>("/container_markers", 1);

    ros::Subscriber sub;
    if (input_type == "custom") {
        auto callback_custom = std::bind(customCallback, std::placeholders::_1, output_dir, voxel_leaf_size, plane_distance_threshold,
                                         cluster_tolerance, min_cluster_size, max_cluster_size, min_length, max_length, min_width, max_width,
                                         min_height, max_height, publish_rate, publish_raw, publish_clustered);
        sub = nh.subscribe<livox_ros_driver2::CustomMsg>(topic, 1, callback_custom);
        ROS_INFO("Subscribed to %s as CustomMsg", topic.c_str());
    } else if (input_type == "pointcloud2") {
        auto callback_cloud = std::bind(cloudCallback, std::placeholders::_1, output_dir, voxel_leaf_size, plane_distance_threshold,
                                        cluster_tolerance, min_cluster_size, max_cluster_size, min_length, max_length, min_width, max_width,
                                        min_height, max_height, publish_rate, publish_raw, publish_clustered);
        sub = nh.subscribe<sensor_msgs::PointCloud2>(topic, 1, callback_cloud);
        ROS_INFO("Subscribed to %s as PointCloud2", topic.c_str());
    } else {
        ROS_ERROR("Invalid input_type: %s. Must be 'custom' or 'pointcloud2'.", input_type.c_str());
        return 1;
    }

    ros::spin();
    return 0;
}