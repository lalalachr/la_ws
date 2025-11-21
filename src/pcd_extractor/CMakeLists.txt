cmake_minimum_required(VERSION 2.8.3)
project(pcd_extractor)

find_package(catkin REQUIRED COMPONENTS
  roscpp
  rosbag
  sensor_msgs
  pcl_conversions
  pcl_ros
  livox_ros_driver2
)

catkin_package()

include_directories(
  ${catkin_INCLUDE_DIRS}
)

add_executable(extract_pcd_from_bag src/extract_pcd_from_bag.cpp)
target_link_libraries(extract_pcd_from_bag ${catkin_LIBRARIES})

add_executable(extract_pcd_from_bag3 src/extract_pcd_from_bag3.cpp)
target_link_libraries(extract_pcd_from_bag3 ${catkin_LIBRARIES})

add_executable(extract_pcd_from_bag4 src/extract_pcd_from_bag4.cpp)
target_link_libraries(extract_pcd_from_bag4 ${catkin_LIBRARIES})

add_executable(extract_pcd_from_bag5 src/extract_pcd_from_bag5.cpp)
target_link_libraries(extract_pcd_from_bag5 ${catkin_LIBRARIES})

add_executable(merge_pcd_from_bag src/merge_pcd_from_bag.cpp)
target_link_libraries(merge_pcd_from_bag ${catkin_LIBRARIES})

add_executable(merge_pcd_from_bag2 src/merge_pcd_from_bag2.cpp)
target_link_libraries(merge_pcd_from_bag2 ${catkin_LIBRARIES})

add_executable(merge_pcd_from_topic src/merge_pcd_from_topic.cpp)
target_link_libraries(merge_pcd_from_topic ${catkin_LIBRARIES})
