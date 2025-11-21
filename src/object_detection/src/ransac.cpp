#include <ros/ros.h>

#include <iostream>
#include <pcl/io/pcd_io.h>
#include <pcl/point_types.h>
#include <pcl/sample_consensus/method_types.h>
#include <pcl/sample_consensus/model_types.h>
#include <pcl/segmentation/sac_segmentation.h>
#include <pcl/filters/extract_indices.h>
#include<pcl/visualization/pcl_visualizer.h>

// 点云分割
int main(int argc, char**argv) 
{
    ros::init(argc, argv, "ransac");
    ros::NodeHandle nh;
    // 从.pcd文件中读取点云数据
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud(new pcl::PointCloud<pcl::PointXYZI>);
    if (pcl::io::loadPCDFile<pcl::PointXYZI>("/home/lala/agv_ws/src/object_detection/data/fusion.pcd", *cloud) == -1)
    {
        PCL_ERROR("Couldn't read file your_point_cloud.pcd\n");
        return (-1);
    }
    double start = ros::Time::now().toSec();
    // 创建SACSegmentation对象并设置参数
    pcl::SACSegmentation<pcl::PointXYZI> seg;
    pcl::ModelCoefficients::Ptr coefficients(new pcl::ModelCoefficients);
    pcl::PointIndices::Ptr inliers(new pcl::PointIndices);

    seg.setOptimizeCoefficients(true);
    seg.setModelType(pcl::SACMODEL_PLANE);  // 使用平面模型
    seg.setMethodType(pcl::SAC_RANSAC);     // 使用RANSAC算法
    seg.setMaxIterations(5000);             // 设置RANSAC的最大迭代次数
    seg.setDistanceThreshold(0.3);         // 设置点到估计平面的距离阈值

    // 执行地面分割
    seg.setInputCloud(cloud);
    seg.segment(*inliers, *coefficients);

    double t1 = ros::Time::now().toSec();

    if (inliers->indices.size() == 0) {
        PCL_ERROR("Could not estimate a planar model for the given dataset.\n");
        return (-1);
    }

    // 从原始点云中提取非地面点
    pcl::PointCloud<pcl::PointXYZI>::Ptr non_ground_cloud(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::ExtractIndices<pcl::PointXYZI> extract;
    extract.setInputCloud(cloud);
    extract.setIndices(inliers);
    extract.setNegative(true); // 设置为true以提取非地面点
    extract.filter(*non_ground_cloud);

    // 从原始点云中提取地面点云
    pcl::PointCloud<pcl::PointXYZI>::Ptr ground_cloud(new pcl::PointCloud<pcl::PointXYZI>);
    extract.setNegative(false); // 设置为false以提取地面点
    extract.filter(*ground_cloud);


    double end = ros::Time::now().toSec();
    double t = end -start;

    // 输出非地面点云的大小
    std::cout << "fusion size::"<<cloud->size()<<";"<<"Non-ground cloud size: " << non_ground_cloud->size() << " points." << std::endl;
    std::cout <<"time_taken: "<<t<<std::endl;

    // 可以在这里进一步处理非地面点云或保存它
    // pcl::visualization::PCLVisualizer viewer("Point Cloud Viewer");
    // viewer.setBackgroundColor(1.0, 1.0, 1.0); // 设置背景颜色为黑色
    // pcl::visualization::PointCloudColorHandlerGenericField<pcl::PointXYZI> color_handler(non_ground_cloud, "intensity");
    // viewer.addPointCloud(non_ground_cloud, color_handler, "cloud");

    pcl::visualization::PCLVisualizer viewer("Point Cloud Viewer");
    viewer.setBackgroundColor(0, 0, 0); // 设置背景颜色为黑色
    // pcl::visualization::PointCloudColorHandlerCustom<pcl::PointXYZI> ground_color_handler(ground_cloud, 128, 0, 128); // 紫色为 RGB(128, 0, 128)
    // pcl::visualization::PointCloudColorHandlerCustom<pcl::PointXYZI> color_handler(non_ground_cloud, 0, 255, 0);
    pcl::visualization::PointCloudColorHandlerCustom<pcl::PointXYZI> color_handler(non_ground_cloud, 255, 255, 255);
    viewer.addPointCloud(non_ground_cloud, color_handler, "non_ground_cloud");
    // viewer.addPointCloud(ground_cloud, ground_color_handler, "ground_cloud");

     while (!viewer.wasStopped())
    {
        viewer.spinOnce();

    }

    return 0;
}
