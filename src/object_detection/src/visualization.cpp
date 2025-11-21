#include<ros/ros.h>
#include<pcl/point_cloud.h>
#include<pcl/io/pcd_io.h>
#include<pcl/visualization/pcl_visualizer.h>

int main(int argc, char** argv)
{
    ros::init(argc, argv, "visualization");
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud1(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud2(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud3(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud4(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud5(new pcl::PointCloud<pcl::PointXYZI>);
    if (pcl::io::loadPCDFile<pcl::PointXYZI>("/home/lala/agv_ws/src/object_detection/data/left.pcd", *cloud1) == -1)
    {
        PCL_ERROR("Couldn't read file my_point_cloud.pcd\n");
        return -1;
    }

    if (pcl::io::loadPCDFile<pcl::PointXYZI>("/home/lala/agv_ws/src/object_detection/data/right.pcd", *cloud2) == -1)
    {
        PCL_ERROR("Couldn't read file my_point_cloud.pcd\n");
        return -1;
    }

    if (pcl::io::loadPCDFile<pcl::PointXYZI>("/home/lala/agv_ws/src/object_detection/data/fusion.pcd", *cloud3) == -1)
    {
        PCL_ERROR("Couldn't read file my_point_cloud.pcd\n");
        return -1;
    }

    if (pcl::io::loadPCDFile<pcl::PointXYZI>("/home/lala/agv_ws/src/object_detection/data/nonground.pcd", *cloud4) == -1)
    {
        PCL_ERROR("Couldn't read file my_point_cloud.pcd\n");
        return -1;
    }

    if (pcl::io::loadPCDFile<pcl::PointXYZI>("/home/lala/agv_ws/src/object_detection/data/ground.pcd", *cloud5) == -1)
    {
        PCL_ERROR("Couldn't read file my_point_cloud.pcd\n");
        return -1;
    }

    // 创建PCL可视化窗口
    pcl::visualization::PCLVisualizer viewer1("Point Cloud Viewer1");
    viewer1.setBackgroundColor(1.0, 1.0, 1.0); // 设置背景颜色为黑色

    pcl::visualization::PCLVisualizer viewer2("Point Cloud Viewer2");
    viewer2.setBackgroundColor(1.0, 1.0, 1.0); // 设置背景颜色为黑色

    pcl::visualization::PCLVisualizer viewer3("Point Cloud Viewer3");
    viewer3.setBackgroundColor(1.0, 1.0, 1.0); // 设置背景颜色为黑色

    pcl::visualization::PCLVisualizer viewer4("Point Cloud Viewer4");
    viewer4.setBackgroundColor(1.0, 1.0, 1.0); // 设置背景颜色为黑色

    pcl::visualization::PCLVisualizer viewer5("Point Cloud Viewer5");
    viewer5.setBackgroundColor(0, 0, 0); // 设置背景颜色为黑色

    // pcl::visualization::PointCloudColorHandlerCustom<pcl::PointXYZI> ground_color_handler(cloud5, 128, 0, 128); // 紫色为 RGB(128, 0, 128)
    pcl::visualization::PointCloudColorHandlerCustom<pcl::PointXYZI> color_handler(cloud4, 255, 255, 255);
    // pcl::visualization::PointCloudColorHandlerCustom<pcl::PointXYZI> color_handler(cloud4, 0, 255, 0);

    // 设置点云颜色为按照强度显示
    pcl::visualization::PointCloudColorHandlerGenericField<pcl::PointXYZI> color_handler1(cloud1, "intensity");
    viewer1.addPointCloud(cloud1, color_handler1, "cloud");

    pcl::visualization::PointCloudColorHandlerGenericField<pcl::PointXYZI> color_handler2(cloud2, "intensity");
    viewer2.addPointCloud(cloud2, color_handler2, "cloud");

    pcl::visualization::PointCloudColorHandlerGenericField<pcl::PointXYZI> color_handler3(cloud3, "intensity");
    viewer3.addPointCloud(cloud3, color_handler3, "cloud");

    pcl::visualization::PointCloudColorHandlerGenericField<pcl::PointXYZI> color_handler4(cloud4, "intensity");
    viewer4.addPointCloud(cloud4, color_handler4, "cloud");
    
    viewer5.addPointCloud(cloud4, color_handler, "non_ground_cloud");
    // viewer5.addPointCloud(cloud5, ground_color_handler, "ground_cloud");

    // while (!viewer1.wasStopped() && !viewer2.wasStopped() && !viewer3.wasStopped() && !viewer4.wasStopped())
    // {
    //     viewer1.spinOnce();
    //     viewer2.spinOnce();
    //     viewer3.spinOnce();
    //     viewer4.spinOnce();
    // }

    while (!viewer5.wasStopped())
    {
        viewer5.spinOnce();

    }


    return 0;
}