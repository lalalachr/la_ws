#include <ros/ros.h>
#include <pcl/io/pcd_io.h>
#include <pcl/point_types.h>
#include <pcl_conversions/pcl_conversions.h>
#include <sensor_msgs/PointCloud2.h>
#include <sys/stat.h>

// 从设定话题里合并设定帧数点云，pcl2格式
class MergePCDFromTopic {
public:
    MergePCDFromTopic(const std::string& output_dir, int frames_per_pcd)
        : output_dir_(output_dir), frames_per_pcd_(frames_per_pcd), frame_count_(0), pcd_index_(0) {
        // 初始化点云
        topic_cloud_.reset(new pcl::PointCloud<pcl::PointXYZI>);

        // 检查并创建输出目录
        if (access(output_dir_.c_str(), F_OK) == -1) {
            if (mkdir(output_dir_.c_str(), 0755) == -1) {
                ROS_ERROR_STREAM("Failed to create output directory: " << output_dir_);
                ros::requestShutdown();
            } else {
                ROS_INFO_STREAM("Created output directory: " << output_dir_);
            }
        }
    }

    void callback(const sensor_msgs::PointCloud2::ConstPtr& cloud_msg) {
        if (cloud_msg == nullptr) {
            ROS_WARN("Received null PointCloud2 message.");
            return;
        }

        ROS_INFO("Processing frame %d.", frame_count_);

        // 将 sensor_msgs::PointCloud2 转换为 pcl::PointCloud<pcl::PointXYZI>
        pcl::PointCloud<pcl::PointXYZI> cloud;
        pcl::fromROSMsg(*cloud_msg, cloud);

        // 添加到累积点云
        *topic_cloud_ += cloud;
        frame_count_++;

        // 每达到指定帧数，保存 PCD
        if (frame_count_ >= frames_per_pcd_) {
            if (topic_cloud_->empty()) {
                ROS_WARN("Empty cloud, skipping save.");
                reset();
                return;
            }

            // 保存原始格式 PCD（PointXYZI）
            std::stringstream ss_raw;
            ss_raw << output_dir_ << "" << pcd_index_ << ".pcd";
            topic_cloud_->width = topic_cloud_->points.size();
            topic_cloud_->height = 1;
            topic_cloud_->is_dense = false;
            if (pcl::io::savePCDFileASCII(ss_raw.str(), *topic_cloud_) == 0) {
                ROS_INFO("Successfully saved raw PCD: %s", ss_raw.str().c_str());
            } else {
                ROS_ERROR("Failed to save raw PCD: %s", ss_raw.str().c_str());
            }

            // // 转换为 PointCloud2 格式并保存为 PointXYZI
            // pcl::PCLPointCloud2 pcl_pc2;
            // pcl::toPCLPointCloud2(*topic_cloud_, pcl_pc2);
            // pcl::PointCloud<pcl::PointXYZI> temp_cloud;
            // pcl::fromPCLPointCloud2(pcl_pc2, temp_cloud);
            // std::stringstream ss_pcl2;
            // ss_pcl2 << output_dir_ << "/pcl2_merged_" << pcd_index_ << ".pcd";
            // if (pcl::io::savePCDFileASCII(ss_pcl2.str(), temp_cloud) == 0) {
            //     ROS_INFO("Successfully saved PointCloud2-compatible PCD: %s", ss_pcl2.str().c_str());
            // } else {
            //     ROS_ERROR("Failed to save PointCloud2-compatible PCD: %s", ss_pcl2.str().c_str());
            // }

            // 重置
            reset();
            pcd_index_++;
        }
    }

private:
    void reset() {
        topic_cloud_->clear();
        frame_count_ = 0;
    }

    std::string output_dir_;
    int frames_per_pcd_;
    int frame_count_;
    int pcd_index_;
    pcl::PointCloud<pcl::PointXYZI>::Ptr topic_cloud_;
};

int main(int argc, char** argv) {
    ros::init(argc, argv, "merge_pcd_from_topic");
    ROS_INFO("Program started.");

    if (argc < 2) {
        ROS_INFO("Usage: %s <output_dir>", argv[0]);
        return 1;
    }

    std::string output_dir = argv[1];
    ROS_INFO("Output directory: %s", output_dir.c_str());

    ros::NodeHandle nh;
    int frames_per_pcd;
    nh.param<int>("frames_per_pcd", frames_per_pcd, 10);  // 默认每 20 帧合成一个 PCD
    ROS_INFO("Frames per PCD: %d", frames_per_pcd);

    MergePCDFromTopic merger(output_dir, frames_per_pcd);

    // 订阅 /merged_cloud 话题
    ros::Subscriber sub = nh.subscribe<sensor_msgs::PointCloud2>("/merged_cloud", 10, 
                                                                boost::bind(&MergePCDFromTopic::callback, &merger, _1));

    ros::spin();  // 保持节点运行，处理回调

    ROS_INFO("Finished processing.");
    return 0;
}