cmake_minimum_required(VERSION 3.0.2)
project(keyhole_detector)


find_package(catkin REQUIRED COMPONENTS
  cv_bridge
  rospy
  sensor_msgs
  std_msgs
  message_generation
)

add_message_files(
  FILES
  KeyholeResult.msg
  KeyholePairResult.msg
  ControlCommand.msg
  ControllerState.msg
)

generate_messages(
  DEPENDENCIES
  std_msgs
  sensor_msgs
)

catkin_package(
  CATKIN_DEPENDS message_runtime std_msgs sensor_msgs
)

include_directories(
# include
  ${catkin_INCLUDE_DIRS}
)

