#include <ros/ros.h>
#include <pcl/io/pcd_io.h>
#include <pcl/point_types.h>
#include <pcl_conversions/pcl_conversions.h>
#include <rosbag/bag.h>
#include <rosbag/view.h>
#include <boost/foreach.hpp>
#include <sys/stat.h>
#include <livox_ros_driver2/CustomMsg.h>

// 转换函数：将指定帧数CustomMsg添加到PCL点云
void addCustomMsgToPointCloud(const livox_ros_driver2::CustomMsg& custom_msg, 
                              pcl::PointCloud<pcl::PointXYZI>& cloud) {
    for (const auto& point : custom_msg.points) {
        pcl::PointXYZI pt;
        pt.x = point.x;
        pt.y = point.y;
        pt.z = point.z;
        pt.intensity = point.reflectivity;
        cloud.push_back(pt);
    }
}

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
    nh.param<int>("frames_per_pcd", frames_per_pcd, 20); // 默认每10帧合成一个PCD

    ROS_INFO("Bag file: %s", bag_file.c_str());
    ROS_INFO("Output directory: %s", output_dir.c_str());
    ROS_INFO("Frames per PCD: %d", frames_per_pcd);

    // 检查并创建输出目录
    if (access(output_dir.c_str(), F_OK) == -1) {
        if (mkdir(output_dir.c_str(), 0755) == -1) {
            ROS_ERROR_STREAM("Failed to create output directory: " << output_dir);
            return 1;
        } else {
            ROS_INFO_STREAM("Created output directory: " << output_dir);
        }
    }

    // 打开bag文件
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

    // 定义话题及其frame_id（仅保留一个话题用于测试）
    std::map<std::string, std::string> topic_frame_map = {
        // {"/merged_cloud", "merged_cloud"},
        // {"/livox/lidar_192_168_8_112", "livox_lidar_192_168_8_112"},
        // {"/livox/lidar_192_168_8_116", "livox_lidar_192_168_8_116"},
        {"/livox/lidar_192_168_8_122", "livox_lidar_192_168_8_122"},
        // {"/livox/lidar_192_168_8_142", "livox_lidar_192_168_8_142"}
    };

    // 创建bag视图，包含话题
    std::vector<std::string> topics;
    for (const auto& topic_frame : topic_frame_map) {
        topics.push_back(topic_frame.first);
    }
    rosbag::View view(bag, rosbag::TopicQuery(topics));
    ROS_INFO("Starting to process messages.");

    // 每个话题的点云和帧计数
    std::map<std::string, pcl::PointCloud<pcl::PointXYZI>::Ptr> topic_clouds;
    std::map<std::string, int> frame_counts;
    for (const auto& topic : topics) {
        topic_clouds[topic] = pcl::PointCloud<pcl::PointXYZI>::Ptr(new pcl::PointCloud<pcl::PointXYZI>);
        frame_counts[topic] = 0;
    }

    int pcd_index = 0;
    BOOST_FOREACH(rosbag::MessageInstance const m, view)
    {
        livox_ros_driver2::CustomMsg::ConstPtr custom_msg = m.instantiate<livox_ros_driver2::CustomMsg>();
        if (custom_msg != nullptr)
        {
            std::string topic = m.getTopic();
            int& frame_count = frame_counts[topic];
            ROS_INFO("Processing frame %d for topic %s.", frame_count, topic.c_str());

            // 添加点云数据
            addCustomMsgToPointCloud(*custom_msg, *topic_clouds[topic]);
            frame_count++;

            // 每达到指定帧数，保存PCD
            if (frame_count >= frames_per_pcd) {
                // 保存原始格式PCD（PointXYZI）
                std::stringstream ss_raw;
                std::string topic_suffix = topic.substr(topic.find_last_of("_") + 1);
                ss_raw << output_dir << "/raw_" << topic_suffix << "_" << pcd_index << ".pcd";
                topic_clouds[topic]->width = topic_clouds[topic]->points.size();
                topic_clouds[topic]->height = 1;
                topic_clouds[topic]->is_dense = false;
                if (pcl::io::savePCDFileASCII(ss_raw.str(), *topic_clouds[topic]) == 0) {
                    ROS_INFO("Successfully saved raw PCD: %s", ss_raw.str().c_str());
                } else {
                    ROS_ERROR("Failed to save raw PCD: %s", ss_raw.str().c_str());
                }

                // 转换为PointCloud2格式并保存为PointXYZI
                pcl::PCLPointCloud2 pcl_pc2;
                pcl::toPCLPointCloud2(*topic_clouds[topic], pcl_pc2);
                pcl::PointCloud<pcl::PointXYZI> temp_cloud;
                pcl::fromPCLPointCloud2(pcl_pc2, temp_cloud);
                std::stringstream ss_pcl2;
                ss_pcl2 << output_dir << "/pcl2_" << topic_suffix << "_" << pcd_index << ".pcd";
                if (pcl::io::savePCDFileASCII(ss_pcl2.str(), temp_cloud) == 0) {
                    ROS_INFO("Successfully saved PointCloud2-compatible PCD: %s", ss_pcl2.str().c_str());
                } else {
                    ROS_ERROR("Failed to save PointCloud2-compatible PCD: %s", ss_pcl2.str().c_str());
                }

                // 重置点云和帧计数
                topic_clouds[topic]->clear();
                frame_count = 0;
                pcd_index++;
            }
        }
        else
        {
            ROS_WARN("Failed to instantiate CustomMsg message for topic %s.", m.getTopic().c_str());
        }
    }

    // 保存剩余点云（如果有）
    for (const auto& topic : topics) {
        if (!topic_clouds[topic]->empty()) {
            std::string topic_suffix = topic.substr(topic.find_last_of("_") + 1);
            std::stringstream ss_raw;
            ss_raw << output_dir << "/raw_" << topic_suffix << "_" << pcd_index << ".pcd";
            topic_clouds[topic]->width = topic_clouds[topic]->points.size();
            topic_clouds[topic]->height = 1;
            topic_clouds[topic]->is_dense = false;
            if (pcl::io::savePCDFileASCII(ss_raw.str(), *topic_clouds[topic]) == 0) {
                ROS_INFO("Successfully saved raw PCD: %s", ss_raw.str().c_str());
            } else {
                ROS_ERROR("Failed to save raw PCD: %s", ss_raw.str().c_str());
            }

            pcl::PCLPointCloud2 pcl_pc2;
            pcl::toPCLPointCloud2(*topic_clouds[topic], pcl_pc2);
            pcl::PointCloud<pcl::PointXYZI> temp_cloud;
            pcl::fromPCLPointCloud2(pcl_pc2, temp_cloud);
            std::stringstream ss_pcl2;
            ss_pcl2 << output_dir << "/pcl2_" << topic_suffix << "_" << pcd_index << ".pcd";
            if (pcl::io::savePCDFileASCII(ss_pcl2.str(), temp_cloud) == 0) {
                ROS_INFO("Successfully saved PointCloud2-compatible PCD: %s", ss_pcl2.str().c_str());
            } else {
                ROS_ERROR("Failed to save PointCloud2-compatible PCD: %s", ss_pcl2.str().c_str());
            }
        }
    }

    bag.close();
    ROS_INFO("Finished processing bag file.");
    return 0;
}