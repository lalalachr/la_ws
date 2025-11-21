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
#include <functional>
#include <deque>

// 全局发布者
ros::Publisher pose_pub;
ros::Publisher marker_pub;

// 全局缓冲区和计数器
std::deque<livox_ros_driver2::CustomMsg> msg_buffer;
int frame_count = 0;
int merge_frame_count;

// 转换函数：将 CustomMsg 转换为 PointCloud2
void convertCustomMsgToPointCloud2(const livox_ros_driver2::CustomMsg& custom_msg, sensor_msgs::PointCloud2& cloud_out) {
    cloud_out.header = custom_msg.header;
    cloud_out.height = 1;
    cloud_out.width = custom_msg.point_num;
    cloud_out.is_dense = false;
    cloud_out.is_bigendian = false;

    sensor_msgs::PointField field_x, field_y, field_z, field_reflectivity;
    field_x.name = "x"; field_x.offset = 0; field_x.datatype = sensor_msgs::PointField::FLOAT32; field_x.count = 1;
    field_y.name = "y"; field_y.offset = 4; field_y.datatype = sensor_msgs::PointField::FLOAT32; field_y.count = 1;
    field_z.name = "z"; field_z.offset = 8; field_z.datatype = sensor_msgs::PointField::FLOAT32; field_z.count = 1;
    field_reflectivity.name = "reflectivity"; field_reflectivity.offset = 12; field_reflectivity.datatype = sensor_msgs::PointField::FLOAT32; field_reflectivity.count = 1;

    cloud_out.fields = {field_x, field_y, field_z, field_reflectivity};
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
sensor_msgs::PointCloud2 mergePointClouds(const std::deque<livox_ros_driver2::CustomMsg>& buffer) {
    sensor_msgs::PointCloud2 merged_cloud;
    merged_cloud.header = buffer.front().header;
    merged_cloud.height = 1;
    merged_cloud.is_dense = false;
    merged_cloud.is_bigendian = false;

    size_t total_points = 0;
    for (const auto& msg : buffer) {
        total_points += msg.point_num;
    }

    merged_cloud.width = total_points;
    merged_cloud.point_step = 16;
    merged_cloud.row_step = merged_cloud.point_step * merged_cloud.width;
    merged_cloud.data.resize(merged_cloud.row_step);

    // 手动构造并添加字段
    sensor_msgs::PointField field_x, field_y, field_z, field_reflectivity;
    field_x.name = "x"; field_x.offset = 0; field_x.datatype = sensor_msgs::PointField::FLOAT32; field_x.count = 1;
    field_y.name = "y"; field_y.offset = 4; field_y.datatype = sensor_msgs::PointField::FLOAT32; field_y.count = 1;
    field_z.name = "z"; field_z.offset = 8; field_z.datatype = sensor_msgs::PointField::FLOAT32; field_z.count = 1;
    field_reflectivity.name = "reflectivity"; field_reflectivity.offset = 12; field_reflectivity.datatype = sensor_msgs::PointField::FLOAT32; field_reflectivity.count = 1;

    merged_cloud.fields.clear();
    merged_cloud.fields.push_back(field_x);
    merged_cloud.fields.push_back(field_y);
    merged_cloud.fields.push_back(field_z);
    merged_cloud.fields.push_back(field_reflectivity);

    // 合并数据
    size_t offset = 0;
    for (const auto& msg : buffer) {
        sensor_msgs::PointCloud2 cloud_msg;
        convertCustomMsgToPointCloud2(msg, cloud_msg);
        memcpy(&merged_cloud.data[offset], &cloud_msg.data[0], cloud_msg.data.size());
        offset += cloud_msg.data.size();
    }

    return merged_cloud;
}

// 回调函数：处理雷达话题并缓冲
void lidarCallback(const livox_ros_driver2::CustomMsg::ConstPtr& msg, const std::string& output_dir,
                   float voxel_leaf_size, float plane_distance_threshold, float cluster_tolerance,
                   int min_cluster_size, int max_cluster_size, float min_length, float max_length,
                   float min_width, float max_width, float min_height, float max_height) {
    msg_buffer.push_back(*msg);
    frame_count++;

    if (frame_count >= merge_frame_count) {
        // 合并点云
        sensor_msgs::PointCloud2 merged_cloud = mergePointClouds(msg_buffer);
        pcl::PCLPointCloud2 pcl_pc2;
        pcl_conversions::toPCL(merged_cloud, pcl_pc2);
        pcl::PointCloud<pcl::PointXYZI>::Ptr cloud(new pcl::PointCloud<pcl::PointXYZI>);
        pcl::fromPCLPointCloud2(pcl_pc2, *cloud);
        std::string merged_path = output_dir + "/merged.pcd";
        pcl::io::savePCDFileASCII(merged_path, *cloud);
        ROS_INFO("Saved merged point cloud to %s", merged_path.c_str());

        // 2. 体视滤波（Voxel Grid Filtering）
        pcl::PointCloud<pcl::PointXYZI>::Ptr cloud_filtered(new pcl::PointCloud<pcl::PointXYZI>);
        pcl::VoxelGrid<pcl::PointXYZI> voxel_filter;
        voxel_filter.setInputCloud(cloud);
        voxel_filter.setLeafSize(voxel_leaf_size, voxel_leaf_size, voxel_leaf_size);
        voxel_filter.filter(*cloud_filtered);
        std::string filtered_path = output_dir + "/filtered.pcd";
        pcl::io::savePCDFileASCII(filtered_path, *cloud_filtered);
        ROS_INFO("Saved filtered point cloud to %s", filtered_path.c_str());

        // 3. 地面分割（RANSAC）
        pcl::PointCloud<pcl::PointXYZI>::Ptr cloud_no_ground(new pcl::PointCloud<pcl::PointXYZI>);
        pcl::SACSegmentation<pcl::PointXYZI> seg;
        pcl::PointIndices::Ptr inliers(new pcl::PointIndices);
        pcl::ModelCoefficients::Ptr coefficients(new pcl::ModelCoefficients);
        seg.setOptimizeCoefficients(true);
        seg.setModelType(pcl::SACMODEL_PLANE);
        seg.setMethodType(pcl::SAC_RANSAC);
        seg.setDistanceThreshold(plane_distance_threshold);
        seg.setInputCloud(cloud_filtered);
        seg.segment(*inliers, *coefficients);

        pcl::ExtractIndices<pcl::PointXYZI> extract;
        extract.setInputCloud(cloud_filtered);
        extract.setIndices(inliers);
        extract.setNegative(true);
        extract.filter(*cloud_no_ground);
        std::string no_ground_path = output_dir + "/no_ground.pcd";
        pcl::io::savePCDFileASCII(no_ground_path, *cloud_no_ground);
        ROS_INFO("Saved no-ground point cloud to %s", no_ground_path.c_str());

        // 4. 欧几里得聚类
        pcl::search::KdTree<pcl::PointXYZI>::Ptr tree(new pcl::search::KdTree<pcl::PointXYZI>);
        tree->setInputCloud(cloud_no_ground);
        std::vector<pcl::PointIndices> cluster_indices;
        pcl::EuclideanClusterExtraction<pcl::PointXYZI> ec;
        ec.setClusterTolerance(cluster_tolerance);
        ec.setMinClusterSize(min_cluster_size);
        ec.setMaxClusterSize(max_cluster_size);
        ec.setSearchMethod(tree);
        ec.setInputCloud(cloud_no_ground);
        ec.extract(cluster_indices);

        // 5. 创建合并的点云并处理簇
        pcl::PointCloud<pcl::PointXYZRGB>::Ptr clusters(new pcl::PointCloud<pcl::PointXYZRGB>);
        clusters->width = 0;
        clusters->height = 1;
        clusters->is_dense = false;

        geometry_msgs::PoseArray container_poses;
        visualization_msgs::MarkerArray marker_array;
        container_poses.header.frame_id = "base_link";
        container_poses.header.stamp = ros::Time::now();

        std::vector<std::array<std::uint8_t, 3>> colors = {{255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 0}, {0, 255, 255}};
        int cluster_id = 0;
        for (const auto& indices : cluster_indices) {
            pcl::PointCloud<pcl::PointXYZI>::Ptr cluster(new pcl::PointCloud<pcl::PointXYZI>);
            for (const auto& idx : indices.indices) {
                cluster->push_back((*cloud_no_ground)[idx]);
            }

            Eigen::Vector4f centroid;
            pcl::compute3DCentroid(*cluster, centroid);
            ROS_INFO("Cluster %d Centroid: (%.2f, %.2f, %.2f)", cluster_id, centroid[0], centroid[1], centroid[2]);

            pcl::PointXYZI min_pt, max_pt;
            pcl::getMinMax3D(*cluster, min_pt, max_pt);
            float length = max_pt.x - min_pt.x;
            float width = max_pt.y - min_pt.y;
            float height = max_pt.z - min_pt.z;
            ROS_INFO("Cluster %d: Length=%.2f, Width=%.2f, Height=%.2f", cluster_id, length, width, height);

            if (length > min_length && length < max_length &&
                width > min_width && width < max_width &&
                height > min_height && height < max_height) {
                geometry_msgs::Pose pose;
                pose.position.x = centroid[0];
                pose.position.y = centroid[1];
                pose.position.z = centroid[2];
                container_poses.poses.push_back(pose);

                visualization_msgs::Marker marker;
                marker.header = container_poses.header;
                marker.ns = "container_boxes";
                marker.id = cluster_id;
                marker.type = visualization_msgs::Marker::CUBE;
                marker.action = visualization_msgs::Marker::ADD;
                marker.pose.position.x = (min_pt.x + max_pt.x) / 2.0;
                marker.pose.position.y = (min_pt.y + max_pt.y) / 2.0;
                marker.pose.position.z = (min_pt.z + max_pt.z) / 2.0;
                marker.pose.orientation.w = 1.0;
                marker.scale.x = length;
                marker.scale.y = width;
                marker.scale.z = height;
                marker.color.r = 0.0;
                marker.color.g = 1.0;
                marker.color.b = 0.0;
                marker.color.a = 0.5;
                marker.lifetime = ros::Duration();
                marker_array.markers.push_back(marker);

                std::uint8_t r = colors[cluster_id % colors.size()][0];
                std::uint8_t g = colors[cluster_id % colors.size()][1];
                std::uint8_t b = colors[cluster_id % colors.size()][2];
                for (const auto& pt : cluster->points) {
                    pcl::PointXYZRGB p;
                    p.x = pt.x; p.y = pt.y; p.z = pt.z;
                    p.r = r; p.g = g; p.b = b;
                    clusters->push_back(p);
                }
                cluster_id++;
            }
        }

        // 6. 保存聚类点云
        std::string clusters_path = output_dir + "/clusters.pcd";
        clusters->width = clusters->points.size();
        clusters->height = 1;
        clusters->is_dense = false;
        pcl::io::savePCDFileASCII(clusters_path, *clusters);
        ROS_INFO("Saved clustered point cloud to %s", clusters_path.c_str());

        // 7. 发布消息
        pose_pub.publish(container_poses);
        marker_pub.publish(marker_array);
        ROS_INFO("Detected %lu containers", container_poses.poses.size());

        // 清空缓冲区并重置计数器
        msg_buffer.clear();
        frame_count = 0;
    }
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "container_detect_from_bag");
    ros::NodeHandle nh("~");

    // 获取参数
    std::string output_dir, topic;
    int merge_frame_count_param;
    float voxel_leaf_size, plane_distance_threshold, cluster_tolerance;
    int min_cluster_size, max_cluster_size;
    float min_length, max_length, min_width, max_width, min_height, max_height;

    nh.param<std::string>("output_dir", output_dir, "/home/lala/data/output");
    nh.param<std::string>("topic", topic, "/livox/lidar_192_168_8_112");
    nh.param<int>("merge_frame_count", merge_frame_count_param, 10); // 默认合并10帧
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

    // 日志检查参数
    ROS_INFO("output_dir: %s", output_dir.c_str());
    ROS_INFO("topic: %s", topic.c_str());
    ROS_INFO("merge_frame_count: %d", merge_frame_count);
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
    pose_pub = nh.advertise<geometry_msgs::PoseArray>("/container_poses", 1);
    marker_pub = nh.advertise<visualization_msgs::MarkerArray>("/container_markers", 1);

    // 订阅雷达话题，使用 std::bind
    auto callback = std::bind(lidarCallback, std::placeholders::_1,
                             output_dir, voxel_leaf_size, plane_distance_threshold,
                             cluster_tolerance, min_cluster_size, max_cluster_size,
                             min_length, max_length, min_width, max_width,
                             min_height, max_height);
    ros::Subscriber sub = nh.subscribe<livox_ros_driver2::CustomMsg>(topic, 1, callback);

    ros::spin();
    return 0;
}