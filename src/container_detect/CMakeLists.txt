cmake_minimum_required(VERSION 3.0.2)
project(container_detect)


find_package(catkin REQUIRED COMPONENTS
  roscpp
  sensor_msgs 
  geometry_msgs 
  std_msgs 
  visualization_msgs 
  pcl_conversions 
  pcl_ros
  livox_ros_driver2
)


catkin_package(
#  INCLUDE_DIRS include
#  LIBRARIES container_detect
#  CATKIN_DEPENDS roscpp
#  DEPENDS system_lib
)

###########
## Build ##
###########

## Specify additional locations of header files
## Your package locations should be listed before other locations
include_directories(
# include
  ${catkin_INCLUDE_DIRS}
)

find_package(PCL REQUIRED)
include_directories( ${catkin_INCLUDE_DIRS} ${PCL_INCLUDE_DIRS} )
link_directories(${PCL_LIBRARY_DIRS})
add_definitions(${PCL_DEFINITIONS})

add_executable(container_detect ./src/container_detect.cpp)
target_link_libraries(container_detect ${PCL_LIBRARIES})
target_link_libraries(container_detect ${catkin_LIBRARIES})
add_dependencies(container_detect ${catkin_EXPORTED_TARGETS})

add_executable(container_detect_from_bag ./src/container_detect_from_bag.cpp)
target_link_libraries(container_detect_from_bag ${PCL_LIBRARIES})
target_link_libraries(container_detect_from_bag ${catkin_LIBRARIES})
add_dependencies(container_detect_from_bag ${catkin_EXPORTED_TARGETS})

add_executable(container_detect_from_bag_livox ./src/container_detect_from_bag_livox.cpp)
target_link_libraries(container_detect_from_bag_livox ${PCL_LIBRARIES})
target_link_libraries(container_detect_from_bag_livox ${catkin_LIBRARIES})
add_dependencies(container_detect_from_bag_livox ${catkin_EXPORTED_TARGETS})
