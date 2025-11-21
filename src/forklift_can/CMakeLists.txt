cmake_minimum_required(VERSION 3.0.2)
project(forklift_can)

add_compile_options(-std=c++14 -Wall -Wextra)

find_package(catkin REQUIRED COMPONENTS
  roscpp
  std_msgs
  message_generation
)

add_message_files(
  FILES
  ForkliftStatus.msg
)

generate_messages(
  DEPENDENCIES
  std_msgs
)

catkin_package(
  INCLUDE_DIRS include
  CATKIN_DEPENDS roscpp std_msgs message_runtime
)

include_directories(
  include
  ${catkin_INCLUDE_DIRS}
)

link_directories(
  lib # 相对路径，指定动态链接库的访问路径
  ${catkin_LIB_DIRS}
)

add_executable(can_receiver_vendor src/can_receiver_vendor.cpp)
add_dependencies(can_receiver_vendor ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_link_libraries(can_receiver_vendor ${catkin_LIBRARIES} controlcan)

add_executable(can_receiver_node src/can_receiver_node.cpp)
add_dependencies(can_receiver_node ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_link_libraries(can_receiver_node ${catkin_LIBRARIES} controlcan)


add_executable(can_sender_vendor src/can_sender_vendor.cpp)
add_dependencies(can_sender_vendor ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_link_libraries(can_sender_vendor ${catkin_LIBRARIES} controlcan)

add_executable(can_driver_vendor src/can_driver_vendor.cpp)
add_dependencies(can_driver_vendor ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_link_libraries(can_driver_vendor ${catkin_LIBRARIES} controlcan)

add_executable(keyboard_controller src/keyboard_controller.cpp)
add_dependencies(keyboard_controller ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_link_libraries(keyboard_controller ${catkin_LIBRARIES} controlcan)


install(TARGETS can_receiver_node can_receiver_vendor can_sender_vendor can_driver_vendor keyboard_controller
  RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION})

install(DIRECTORY include/${PROJECT_NAME}/
  DESTINATION ${CATKIN_PACKAGE_INCLUDE_DESTINATION})

install(DIRECTORY msg launch
  DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION})
