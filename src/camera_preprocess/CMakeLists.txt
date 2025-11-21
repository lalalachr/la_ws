cmake_minimum_required(VERSION 3.0.2)
project(camera_preprocess)


find_package(catkin REQUIRED COMPONENTS
  cv_bridge
  rospy
  sensor_msgs
  std_msgs
)


catkin_package(
#  INCLUDE_DIRS include
#  LIBRARIES camera_preprocess
#  CATKIN_DEPENDS cv_bridge rospy sensor_msgs std_msgs
#  DEPENDS system_lib
)

include_directories(
# include
  ${catkin_INCLUDE_DIRS}
)


catkin_install_python(PROGRAMS
  scripts/offline_calibrate.py
  scripts/offline_undistort.py
  scripts/offline_enhance.py  
  scripts/auto_preprocess.py
  DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
)