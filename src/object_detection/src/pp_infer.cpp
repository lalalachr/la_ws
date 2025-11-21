#include <ros/ros.h>
#include <sensor_msgs/PointCloud2.h>

#include <pcl/point_cloud.h>
#include <pcl/point_types.h>    
#include <pcl_conversions/pcl_conversions.h>

#include <vector>

// velodyne数据结构
namespace velodyne_ros {
  struct EIGEN_ALIGN16 Point {
      PCL_ADD_POINT4D;          // 4D点坐标类型
      float intensity;          // 强度
      float time;               // 时间
      uint16_t ring;            // 点所属的线数
      EIGEN_MAKE_ALIGNED_OPERATOR_NEW // 对齐内存
  };
}  // namespace velodyne_ros
POINT_CLOUD_REGISTER_POINT_STRUCT(velodyne_ros::Point,
    (float, x, x)
    (float, y, y)
    (float, z, z)
    (float, intensity, intensity)
    (float, time, time)
    (uint16_t, ring, ring)
) 

// 接收ros点云数据并转换为pcl格式
void callback(const sensor_msgs::PointCloud2::ConstPtr& msg)
{
    pcl::PointCloud<velodyne_ros::Point>::Ptr pc(new pcl::PointCloud<velodyne_ros::Point>);     // 创建一个指向对象的只能指针pc
    pcl::fromROSMsg(*msg, *pc);                                                                 // 将ros点云消息处理成pcl存入pc
    unsigned int num_point_values = pc->size();                                                 // 点云数量
    unsigned int point_zise = pc->points.size();                                                //
    std::vector<float> pcl_data;                                                                // 存储点云x，y，z，intensity数据
    for(const auto& point : pc->points)
    {
        pcl_data.push_back(point.x);
        pcl_data.push_back(point.y);
        pcl_data.push_back(point.z);
        pcl_data.push_back(point.intensity);
    }
    float* points = static_cast<float *>(pcl_data.data());
    unsigned int points_data_size = point_zise * sizeof(float) * 4;

    std::cout<<points_data_size<<std::endl;
    std::cout<<points[0]<<","<<points[1]<<","<<points[2]<<","<<points[3]<<std::endl;
    std::cout<<points[4*point_zise-4]<<","<<points[4*point_zise-3]<<","<<points[4*point_zise-2]<<","<<points[4*point_zise-1]<<","<<std::endl;
}

int main(int argc, char * argv[])
{
    ros::init(argc, argv, "pointcloudtoarray");
    ros::NodeHandle nh;
    ros::Subscriber sub = nh.subscribe<sensor_msgs::PointCloud2>("/velodyne_points",10,callback); 

    ros::spin();
 
    return 0;
}