#include <ros/ros.h>
#include <pcl/io/pcd_io.h>
#include <pcl/point_types.h>
#include <pcl_conversions/pcl_conversions.h>
#include <sensor_msgs/PointCloud2.h>
#include <rosbag/bag.h>
#include <rosbag/view.h>
#include <boost/foreach.hpp>
#include <sys/stat.h>

// 从bag包里合并设定帧数点云，pcl格式
int main(int argc, char** argv)
{
    ros::init(argc, argv, "merge_pcd_from_bag");
    ROS_INFO("Program started.");

    if (argc < 3)
    {
        ROS_INFO("Usage: %s <bag_file> <output_dir>", argv[0]);
        return 1;
    }

    std::string bag_file = argv[1];
    std::string output_dir = argv[2];

    ros::NodeHandle nh;
    int frames_per_pcd;
    nh.param<int>("frames_per_pcd", frames_per_pcd, 20); // Default: merge 20 frames into one PCD

    ROS_INFO("Bag file: %s", bag_file.c_str());
    ROS_INFO("Output directory: %s", output_dir.c_str());
    ROS_INFO("Frames per PCD: %d", frames_per_pcd);

    // Check and create output directory
    if (access(output_dir.c_str(), F_OK) == -1) {
        if (mkdir(output_dir.c_str(), 0755) == -1) {
            ROS_ERROR_STREAM("Failed to create output directory: " << output_dir);
            return 1;
        } else {
            ROS_INFO_STREAM("Created output directory: " << output_dir);
        }
    }

    // Open bag file
    rosbag::Bag bag;
    try
    {
        bag.open(bag_file, rosbag::bagmode::Read);
        ROS_INFO("Successfully opened the bag file.");
    }
    catch (rosbag::BagIOException& e)
    {
        ROS_ERROR_STREAM("Failed to open bag file: " << e.what());
        return 1;
    }

    // Define topic (single topic: /livox/lidar_192_168_8_112)
    std::vector<std::string> topics = {"/livox/lidar_192_168_8_122"};

    // Create bag view
    rosbag::View view(bag, rosbag::TopicQuery(topics));
    ROS_INFO("Starting to process messages.");

    // Point cloud and frame counter
    pcl::PointCloud<pcl::PointXYZI>::Ptr topic_cloud(new pcl::PointCloud<pcl::PointXYZI>);
    int frame_count = 0;
    int pcd_index = 0;

    BOOST_FOREACH(rosbag::MessageInstance const m, view)
    {
        sensor_msgs::PointCloud2::ConstPtr cloud_msg = m.instantiate<sensor_msgs::PointCloud2>();
        if (cloud_msg != nullptr)
        {
            std::string topic = m.getTopic();
            ROS_INFO("Processing frame %d for topic %s.", frame_count, topic.c_str());

            // Convert sensor_msgs::PointCloud2 to pcl::PointCloud<pcl::PointXYZI>
            pcl::PointCloud<pcl::PointXYZI> cloud;
            pcl::fromROSMsg(*cloud_msg, cloud);
            *topic_cloud += cloud;
            frame_count++;

            // Save PCD when reaching the specified number of frames
            if (frame_count >= frames_per_pcd) {
                if (topic_cloud->empty()) {
                    ROS_WARN("Empty cloud, skipping save.");
                    topic_cloud->clear();
                    frame_count = 0;
                    continue;
                }

                // Save PCD file (PointXYZI format)
                std::stringstream ss;
                ss << output_dir << "" << pcd_index << ".pcd";
                topic_cloud->width = topic_cloud->points.size();
                topic_cloud->height = 1;
                topic_cloud->is_dense = false;
                if (pcl::io::savePCDFileASCII(ss.str(), *topic_cloud) == 0) {
                    ROS_INFO("Successfully saved PCD: %s", ss.str().c_str());
                } else {
                    ROS_ERROR("Failed to save PCD: %s", ss.str().c_str());
                }

                // Reset point cloud and frame counter
                topic_cloud->clear();
                frame_count = 0;
                pcd_index++;
            }
        }
        else
        {
            ROS_WARN("Failed to instantiate PointCloud2 message for topic %s.", m.getTopic().c_str());
        }
    }

    // Save remaining point cloud (if any)
    if (!topic_cloud->empty()) {
        std::stringstream ss;
        ss << output_dir << "/lidar_112_" << pcd_index << ".pcd";
        topic_cloud->width = topic_cloud->points.size();
        topic_cloud->height = 1;
        topic_cloud->is_dense = false;
        if (pcl::io::savePCDFileASCII(ss.str(), *topic_cloud) == 0) {
            ROS_INFO("Successfully saved PCD: %s", ss.str().c_str());
        } else {
            ROS_ERROR("Failed to save PCD: %s", ss.str().c_str());
        }
    }

    bag.close();
    ROS_INFO("Finished processing bag file.");
    return 0;
}