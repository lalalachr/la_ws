# generated from genmsg/cmake/pkg-genmsg.cmake.em

message(STATUS "forklift_can: 1 messages, 0 services")

set(MSG_I_FLAGS "-Iforklift_can:/home/lala/la_ws/src/forklift_can/msg;-Istd_msgs:/opt/ros/noetic/share/std_msgs/cmake/../msg")

# Find all generators
find_package(gencpp REQUIRED)
find_package(geneus REQUIRED)
find_package(genlisp REQUIRED)
find_package(gennodejs REQUIRED)
find_package(genpy REQUIRED)

add_custom_target(forklift_can_generate_messages ALL)

# verify that message/service dependencies have not changed since configure



get_filename_component(_filename "/home/lala/la_ws/src/forklift_can/msg/ForkliftStatus.msg" NAME_WE)
add_custom_target(_forklift_can_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "forklift_can" "/home/lala/la_ws/src/forklift_can/msg/ForkliftStatus.msg" ""
)

#
#  langs = gencpp;geneus;genlisp;gennodejs;genpy
#

### Section generating for lang: gencpp
### Generating Messages
_generate_msg_cpp(forklift_can
  "/home/lala/la_ws/src/forklift_can/msg/ForkliftStatus.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/forklift_can
)

### Generating Services

### Generating Module File
_generate_module_cpp(forklift_can
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/forklift_can
  "${ALL_GEN_OUTPUT_FILES_cpp}"
)

add_custom_target(forklift_can_generate_messages_cpp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_cpp}
)
add_dependencies(forklift_can_generate_messages forklift_can_generate_messages_cpp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/lala/la_ws/src/forklift_can/msg/ForkliftStatus.msg" NAME_WE)
add_dependencies(forklift_can_generate_messages_cpp _forklift_can_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(forklift_can_gencpp)
add_dependencies(forklift_can_gencpp forklift_can_generate_messages_cpp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS forklift_can_generate_messages_cpp)

### Section generating for lang: geneus
### Generating Messages
_generate_msg_eus(forklift_can
  "/home/lala/la_ws/src/forklift_can/msg/ForkliftStatus.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/forklift_can
)

### Generating Services

### Generating Module File
_generate_module_eus(forklift_can
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/forklift_can
  "${ALL_GEN_OUTPUT_FILES_eus}"
)

add_custom_target(forklift_can_generate_messages_eus
  DEPENDS ${ALL_GEN_OUTPUT_FILES_eus}
)
add_dependencies(forklift_can_generate_messages forklift_can_generate_messages_eus)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/lala/la_ws/src/forklift_can/msg/ForkliftStatus.msg" NAME_WE)
add_dependencies(forklift_can_generate_messages_eus _forklift_can_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(forklift_can_geneus)
add_dependencies(forklift_can_geneus forklift_can_generate_messages_eus)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS forklift_can_generate_messages_eus)

### Section generating for lang: genlisp
### Generating Messages
_generate_msg_lisp(forklift_can
  "/home/lala/la_ws/src/forklift_can/msg/ForkliftStatus.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/forklift_can
)

### Generating Services

### Generating Module File
_generate_module_lisp(forklift_can
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/forklift_can
  "${ALL_GEN_OUTPUT_FILES_lisp}"
)

add_custom_target(forklift_can_generate_messages_lisp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_lisp}
)
add_dependencies(forklift_can_generate_messages forklift_can_generate_messages_lisp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/lala/la_ws/src/forklift_can/msg/ForkliftStatus.msg" NAME_WE)
add_dependencies(forklift_can_generate_messages_lisp _forklift_can_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(forklift_can_genlisp)
add_dependencies(forklift_can_genlisp forklift_can_generate_messages_lisp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS forklift_can_generate_messages_lisp)

### Section generating for lang: gennodejs
### Generating Messages
_generate_msg_nodejs(forklift_can
  "/home/lala/la_ws/src/forklift_can/msg/ForkliftStatus.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/forklift_can
)

### Generating Services

### Generating Module File
_generate_module_nodejs(forklift_can
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/forklift_can
  "${ALL_GEN_OUTPUT_FILES_nodejs}"
)

add_custom_target(forklift_can_generate_messages_nodejs
  DEPENDS ${ALL_GEN_OUTPUT_FILES_nodejs}
)
add_dependencies(forklift_can_generate_messages forklift_can_generate_messages_nodejs)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/lala/la_ws/src/forklift_can/msg/ForkliftStatus.msg" NAME_WE)
add_dependencies(forklift_can_generate_messages_nodejs _forklift_can_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(forklift_can_gennodejs)
add_dependencies(forklift_can_gennodejs forklift_can_generate_messages_nodejs)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS forklift_can_generate_messages_nodejs)

### Section generating for lang: genpy
### Generating Messages
_generate_msg_py(forklift_can
  "/home/lala/la_ws/src/forklift_can/msg/ForkliftStatus.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/forklift_can
)

### Generating Services

### Generating Module File
_generate_module_py(forklift_can
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/forklift_can
  "${ALL_GEN_OUTPUT_FILES_py}"
)

add_custom_target(forklift_can_generate_messages_py
  DEPENDS ${ALL_GEN_OUTPUT_FILES_py}
)
add_dependencies(forklift_can_generate_messages forklift_can_generate_messages_py)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/lala/la_ws/src/forklift_can/msg/ForkliftStatus.msg" NAME_WE)
add_dependencies(forklift_can_generate_messages_py _forklift_can_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(forklift_can_genpy)
add_dependencies(forklift_can_genpy forklift_can_generate_messages_py)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS forklift_can_generate_messages_py)



if(gencpp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/forklift_can)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/forklift_can
    DESTINATION ${gencpp_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_cpp)
  add_dependencies(forklift_can_generate_messages_cpp std_msgs_generate_messages_cpp)
endif()

if(geneus_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/forklift_can)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/forklift_can
    DESTINATION ${geneus_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_eus)
  add_dependencies(forklift_can_generate_messages_eus std_msgs_generate_messages_eus)
endif()

if(genlisp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/forklift_can)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/forklift_can
    DESTINATION ${genlisp_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_lisp)
  add_dependencies(forklift_can_generate_messages_lisp std_msgs_generate_messages_lisp)
endif()

if(gennodejs_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/forklift_can)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/forklift_can
    DESTINATION ${gennodejs_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_nodejs)
  add_dependencies(forklift_can_generate_messages_nodejs std_msgs_generate_messages_nodejs)
endif()

if(genpy_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/forklift_can)
  install(CODE "execute_process(COMMAND \"/usr/bin/python3\" -m compileall \"${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/forklift_can\")")
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/forklift_can
    DESTINATION ${genpy_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_py)
  add_dependencies(forklift_can_generate_messages_py std_msgs_generate_messages_py)
endif()
