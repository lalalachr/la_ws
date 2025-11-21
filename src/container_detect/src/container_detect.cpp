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

// 定义全局变量
ros::Publisher pose_pub;   // 发布质心坐标
ros::Publisher marker_pub; // 发布边界框

void processPointCloud(const std::string &pcd_file, const std::string &output_dir,
                       float voxel_leaf_size,
                       float plane_distance_threshold,
                       float cluster_tolerance,
                       int min_cluster_size,
                       int max_cluster_size,
                       float min_length, float max_length,
                       float min_width, float max_width,
                       float min_height, float max_height)
{
    // 1. 读取PCD文件
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud(new pcl::PointCloud<pcl::PointXYZI>);
    if (pcl::io::loadPCDFile<pcl::PointXYZI>(pcd_file, *cloud) == -1)
    {
        ROS_ERROR("Couldn't read PCD file: %s", pcd_file.c_str());
        return;
    }
    ROS_INFO("Loaded PCD file with %d points", cloud->size());

    // 2. 体视滤波（Voxel Grid Filtering）降采样
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud_filtered(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::VoxelGrid<pcl::PointXYZI> voxel_filter;
    voxel_filter.setInputCloud(cloud);
    voxel_filter.setLeafSize(voxel_leaf_size, voxel_leaf_size, voxel_leaf_size);
    voxel_filter.filter(*cloud_filtered);
    // 保存过滤后的点云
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
    extract.setNegative(true); // 提取非地面点
    extract.filter(*cloud_no_ground);
    // 保存地面分割后的点云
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

    // 5. 创建合并的点云（使用PointXYZRGB支持颜色）
    pcl::PointCloud<pcl::PointXYZRGB>::Ptr clusters(new pcl::PointCloud<pcl::PointXYZRGB>);
    clusters->width = 0;
    clusters->height = 1;
    clusters->is_dense = false;

    // 6. 处理每个簇，计算质心、尺寸并合并点云
    geometry_msgs::PoseArray container_poses;
    visualization_msgs::MarkerArray marker_array;
    container_poses.header.frame_id = "base_link";
    container_poses.header.stamp = ros::Time::now();

    // 定义颜色列表（每个簇一个RGB三元组）
    std::vector<std::array<std::uint8_t, 3>> colors = {
        {255, 0, 0},   // 红色
        {0, 255, 0},   // 绿色
        {0, 0, 255},   // 蓝色
        {255, 255, 0}, // 黄色
        {0, 255, 255}  // 青色
    };

    int cluster_id = 0;
    for (const auto &indices : cluster_indices)
    {
        pcl::PointCloud<pcl::PointXYZI>::Ptr cluster(new pcl::PointCloud<pcl::PointXYZI>);
        for (const auto &idx : indices.indices)
        {
            cluster->push_back((*cloud_no_ground)[idx]);
        }

        // 计算质心
        Eigen::Vector4f centroid;
        pcl::compute3DCentroid(*cluster, centroid);
        ROS_INFO("Cluster %d Centroid: (%.2f, %.2f, %.2f)", cluster_id, centroid[0], centroid[1], centroid[2]);

        // 计算边界框
        pcl::PointXYZI min_pt, max_pt;
        pcl::getMinMax3D(*cluster, min_pt, max_pt);
        float length = max_pt.x - min_pt.x;
        float width = max_pt.y - min_pt.y;
        float height = max_pt.z - min_pt.z;

        // 打印簇尺寸
        ROS_INFO("Cluster %d: Length=%.2f, Width=%.2f, Height=%.2f", cluster_id, length, width, height);

        // 过滤不符合集装箱尺寸的簇
        if (length > min_length && length < max_length &&
            width > min_width && width < max_width &&
            height > min_height && height < max_height)
        {
            // 添加质心坐标
            geometry_msgs::Pose pose;
            pose.position.x = centroid[0];
            pose.position.y = centroid[1];
            pose.position.z = centroid[2];
            container_poses.poses.push_back(pose);

            // 创建边界框Marker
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

            // 转换簇点云到PointXYZRGB并分配颜色
            std::uint8_t r = colors[cluster_id % colors.size()][0];
            std::uint8_t g = colors[cluster_id % colors.size()][1];
            std::uint8_t b = colors[cluster_id % colors.size()][2];
            for (const auto &pt : cluster->points)
            {
                pcl::PointXYZRGB p;
                p.x = pt.x;
                p.y = pt.y;
                p.z = pt.z;
                p.r = r;
                p.g = g;
                p.b = b;
                clusters->push_back(p);
            }

            // // 添加质心点（红色高亮）
            // pcl::PointXYZRGB centroid_pt;
            // centroid_pt.x = centroid[0];
            // centroid_pt.y = centroid[1];
            // centroid_pt.z = centroid[2];
            // centroid_pt.r = 255;
            // centroid_pt.g = 0;
            // centroid_pt.b = 0;
            // clusters->push_back(centroid_pt);

            // 添加边界框8个顶点（绿色高亮）
            // std::vector<pcl::PointXYZRGB> bbox_points;
            // bbox_points.push_back(pcl::PointXYZRGB{min_pt.x, min_pt.y, min_pt.z, static_cast<uint8_t>(0), static_cast<uint8_t>(255), static_cast<uint8_t>(0)});
            // bbox_points.push_back(pcl::PointXYZRGB{max_pt.x, min_pt.y, min_pt.z, static_cast<uint8_t>(0), static_cast<uint8_t>(255), static_cast<uint8_t>(0)});
            // bbox_points.push_back(pcl::PointXYZRGB{min_pt.x, max_pt.y, min_pt.z, static_cast<uint8_t>(0), static_cast<uint8_t>(255), static_cast<uint8_t>(0)});
            // bbox_points.push_back(pcl::PointXYZRGB{max_pt.x, max_pt.y, min_pt.z, static_cast<uint8_t>(0), static_cast<uint8_t>(255), static_cast<uint8_t>(0)});
            // bbox_points.push_back(pcl::PointXYZRGB{min_pt.x, min_pt.y, max_pt.z, static_cast<uint8_t>(0), static_cast<uint8_t>(255), static_cast<uint8_t>(0)});
            // bbox_points.push_back(pcl::PointXYZRGB{max_pt.x, min_pt.y, max_pt.z, static_cast<uint8_t>(0), static_cast<uint8_t>(255), static_cast<uint8_t>(0)});
            // bbox_points.push_back(pcl::PointXYZRGB{min_pt.x, max_pt.y, max_pt.z, static_cast<uint8_t>(0), static_cast<uint8_t>(255), static_cast<uint8_t>(0)});
            // bbox_points.push_back(pcl::PointXYZRGB{max_pt.x, max_pt.y, max_pt.z, static_cast<uint8_t>(0), static_cast<uint8_t>(255), static_cast<uint8_t>(0)});
            // clusters->insert(clusters->end(), bbox_points.begin(), bbox_points.end());

            cluster_id++;
        }
    }

    // 7. 保存合并的点云
    std::string clusters_path = output_dir + "/clusters.pcd";
    clusters->width = clusters->points.size();
    clusters->height = 1;
    clusters->is_dense = false;
    pcl::io::savePCDFileASCII(clusters_path, *clusters);
    ROS_INFO("Saved all clusters to %s", clusters_path.c_str());

    // 8. 发布消息
    pose_pub.publish(container_poses);
    marker_pub.publish(marker_array);
    ROS_INFO("Detected %lu containers", container_poses.poses.size());
}

int main(int argc, char **argv)
{
    ros::init(argc, argv, "container_detect");
    // ros::NodeHandle nh;
    ros::NodeHandle nh("~");
    // 定义发布者
    pose_pub = nh.advertise<geometry_msgs::PoseArray>("/container_poses", 1);
    marker_pub = nh.advertise<visualization_msgs::MarkerArray>("/container_markers", 1);


    int lalala;
    nh.param("lalala", lalala, 1);
    ROS_INFO("lalala: %d", lalala);
    // 从参数服务器获取参数
    std::string pcd_file, output_dir;
    float voxel_leaf_size, plane_distance_threshold, cluster_tolerance;
    int min_cluster_size, max_cluster_size;
    float min_length, max_length, min_width, max_width, min_height, max_height;

    nh.param<std::string>("pcd_file", pcd_file, "/home/lala/data/bag/livox2pcd");
    nh.param<std::string>("output_dir", output_dir, "/home/lala/data/output");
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

    // 添加日志检查参数
    ROS_INFO("pcd_file: %s", pcd_file.c_str());
    ROS_INFO("output_dir: %s", output_dir.c_str());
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
    if (access(output_dir.c_str(), F_OK) == -1)
    {
        if (mkdir(output_dir.c_str(), 0755) == -1)
        {
            ROS_ERROR_STREAM("Failed to create output directory: " << output_dir);
            return 1;
        }
        ROS_INFO_STREAM("Created output directory: " << output_dir);
    }

    // 处理点云
    processPointCloud(pcd_file, output_dir, voxel_leaf_size, plane_distance_threshold,
                      cluster_tolerance, min_cluster_size, max_cluster_size,
                      min_length, max_length, min_width, max_width, min_height, max_height);

    // 保持发布，RViz需要持续接收消息
    ros::Rate rate(1); // 1Hz
    while (ros::ok())
    {
        ros::spinOnce();
        rate.sleep();
    }

    return 0;
}