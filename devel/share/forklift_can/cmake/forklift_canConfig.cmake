# generated from catkin/cmake/template/pkgConfig.cmake.in

# append elements to a list and remove existing duplicates from the list
# copied from catkin/cmake/list_append_deduplicate.cmake to keep pkgConfig
# self contained
macro(_list_append_deduplicate listname)
  if(NOT "${ARGN}" STREQUAL "")
    if(${listname})
      list(REMOVE_ITEM ${listname} ${ARGN})
    endif()
    list(APPEND ${listname} ${ARGN})
  endif()
endmacro()

# append elements to a list if they are not already in the list
# copied from catkin/cmake/list_append_unique.cmake to keep pkgConfig
# self contained
macro(_list_append_unique listname)
  foreach(_item ${ARGN})
    list(FIND ${listname} ${_item} _index)
    if(_index EQUAL -1)
      list(APPEND ${listname} ${_item})
    endif()
  endforeach()
endmacro()

# pack a list of libraries with optional build configuration keywords
# copied from catkin/cmake/catkin_libraries.cmake to keep pkgConfig
# self contained
macro(_pack_libraries_with_build_configuration VAR)
  set(${VAR} "")
  set(_argn ${ARGN})
  list(LENGTH _argn _count)
  set(_index 0)
  while(${_index} LESS ${_count})
    list(GET _argn ${_index} lib)
    if("${lib}" MATCHES "^(debug|optimized|general)$")
      math(EXPR _index "${_index} + 1")
      if(${_index} EQUAL ${_count})
        message(FATAL_ERROR "_pack_libraries_with_build_configuration() the list of libraries '${ARGN}' ends with '${lib}' which is a build configuration keyword and must be followed by a library")
      endif()
      list(GET _argn ${_index} library)
      list(APPEND ${VAR} "${lib}${CATKIN_BUILD_CONFIGURATION_KEYWORD_SEPARATOR}${library}")
    else()
      list(APPEND ${VAR} "${lib}")
    endif()
    math(EXPR _index "${_index} + 1")
  endwhile()
endmacro()

# unpack a list of libraries with optional build configuration keyword prefixes
# copied from catkin/cmake/catkin_libraries.cmake to keep pkgConfig
# self contained
macro(_unpack_libraries_with_build_configuration VAR)
  set(${VAR} "")
  foreach(lib ${ARGN})
    string(REGEX REPLACE "^(debug|optimized|general)${CATKIN_BUILD_CONFIGURATION_KEYWORD_SEPARATOR}(.+)$" "\\1;\\2" lib "${lib}")
    list(APPEND ${VAR} "${lib}")
  endforeach()
endmacro()


if(forklift_can_CONFIG_INCLUDED)
  return()
endif()
set(forklift_can_CONFIG_INCLUDED TRUE)

# set variables for source/devel/install prefixes
if("TRUE" STREQUAL "TRUE")
  set(forklift_can_SOURCE_PREFIX /home/lala/la_ws/src/forklift_can)
  set(forklift_can_DEVEL_PREFIX /home/lala/la_ws/devel)
  set(forklift_can_INSTALL_PREFIX "")
  set(forklift_can_PREFIX ${forklift_can_DEVEL_PREFIX})
else()
  set(forklift_can_SOURCE_PREFIX "")
  set(forklift_can_DEVEL_PREFIX "")
  set(forklift_can_INSTALL_PREFIX /home/lala/la_ws/install)
  set(forklift_can_PREFIX ${forklift_can_INSTALL_PREFIX})
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "WARNING: package 'forklift_can' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  message("${_msg}")
endif()

# flag project as catkin-based to distinguish if a find_package()-ed project is a catkin project
set(forklift_can_FOUND_CATKIN_PROJECT TRUE)

if(NOT "/home/lala/la_ws/devel/include;/home/lala/la_ws/src/forklift_can/include " STREQUAL " ")
  set(forklift_can_INCLUDE_DIRS "")
  set(_include_dirs "/home/lala/la_ws/devel/include;/home/lala/la_ws/src/forklift_can/include")
  if(NOT " " STREQUAL " ")
    set(_report "Check the issue tracker '' and consider creating a ticket if the problem has not been reported yet.")
  elseif(NOT " " STREQUAL " ")
    set(_report "Check the website '' for information and consider reporting the problem.")
  else()
    set(_report "Report the problem to the maintainer 'lala <lala@todo.todo>' and request to fix the problem.")
  endif()
  foreach(idir ${_include_dirs})
    if(IS_ABSOLUTE ${idir} AND IS_DIRECTORY ${idir})
      set(include ${idir})
    elseif("${idir} " STREQUAL "include ")
      get_filename_component(include "${forklift_can_DIR}/../../../include" ABSOLUTE)
      if(NOT IS_DIRECTORY ${include})
        message(FATAL_ERROR "Project 'forklift_can' specifies '${idir}' as an include dir, which is not found.  It does not exist in '${include}'.  ${_report}")
      endif()
    else()
      message(FATAL_ERROR "Project 'forklift_can' specifies '${idir}' as an include dir, which is not found.  It does neither exist as an absolute directory nor in '/home/lala/la_ws/src/forklift_can/${idir}'.  ${_report}")
    endif()
    _list_append_unique(forklift_can_INCLUDE_DIRS ${include})
  endforeach()
endif()

set(libraries "")
foreach(library ${libraries})
  # keep build configuration keywords, generator expressions, target names, and absolute libraries as-is
  if("${library}" MATCHES "^(debug|optimized|general)$")
    list(APPEND forklift_can_LIBRARIES ${library})
  elseif(${library} MATCHES "^-l")
    list(APPEND forklift_can_LIBRARIES ${library})
  elseif(${library} MATCHES "^-")
    # This is a linker flag/option (like -pthread)
    # There's no standard variable for these, so create an interface library to hold it
    if(NOT forklift_can_NUM_DUMMY_TARGETS)
      set(forklift_can_NUM_DUMMY_TARGETS 0)
    endif()
    # Make sure the target name is unique
    set(interface_target_name "catkin::forklift_can::wrapped-linker-option${forklift_can_NUM_DUMMY_TARGETS}")
    while(TARGET "${interface_target_name}")
      math(EXPR forklift_can_NUM_DUMMY_TARGETS "${forklift_can_NUM_DUMMY_TARGETS}+1")
      set(interface_target_name "catkin::forklift_can::wrapped-linker-option${forklift_can_NUM_DUMMY_TARGETS}")
    endwhile()
    add_library("${interface_target_name}" INTERFACE IMPORTED)
    if("${CMAKE_VERSION}" VERSION_LESS "3.13.0")
      set_property(
        TARGET
        "${interface_target_name}"
        APPEND PROPERTY
        INTERFACE_LINK_LIBRARIES "${library}")
    else()
      target_link_options("${interface_target_name}" INTERFACE "${library}")
    endif()
    list(APPEND forklift_can_LIBRARIES "${interface_target_name}")
  elseif(${library} MATCHES "^\\$<")
    list(APPEND forklift_can_LIBRARIES ${library})
  elseif(TARGET ${library})
    list(APPEND forklift_can_LIBRARIES ${library})
  elseif(IS_ABSOLUTE ${library})
    list(APPEND forklift_can_LIBRARIES ${library})
  else()
    set(lib_path "")
    set(lib "${library}-NOTFOUND")
    # since the path where the library is found is returned we have to iterate over the paths manually
    foreach(path /home/lala/la_ws/devel/lib;/home/lala/la_ws/devel/lib;/opt/ros/noetic/lib)
      find_library(lib ${library}
        PATHS ${path}
        NO_DEFAULT_PATH NO_CMAKE_FIND_ROOT_PATH)
      if(lib)
        set(lib_path ${path})
        break()
      endif()
    endforeach()
    if(lib)
      _list_append_unique(forklift_can_LIBRARY_DIRS ${lib_path})
      list(APPEND forklift_can_LIBRARIES ${lib})
    else()
      # as a fall back for non-catkin libraries try to search globally
      find_library(lib ${library})
      if(NOT lib)
        message(FATAL_ERROR "Project '${PROJECT_NAME}' tried to find library '${library}'.  The library is neither a target nor built/installed properly.  Did you compile project 'forklift_can'?  Did you find_package() it before the subdirectory containing its code is included?")
      endif()
      list(APPEND forklift_can_LIBRARIES ${lib})
    endif()
  endif()
endforeach()

set(forklift_can_EXPORTED_TARGETS "forklift_can_generate_messages_cpp;forklift_can_generate_messages_eus;forklift_can_generate_messages_lisp;forklift_can_generate_messages_nodejs;forklift_can_generate_messages_py")
# create dummy targets for exported code generation targets to make life of users easier
foreach(t ${forklift_can_EXPORTED_TARGETS})
  if(NOT TARGET ${t})
    add_custom_target(${t})
  endif()
endforeach()

set(depends "roscpp;std_msgs;message_runtime")
foreach(depend ${depends})
  string(REPLACE " " ";" depend_list ${depend})
  # the package name of the dependency must be kept in a unique variable so that it is not overwritten in recursive calls
  list(GET depend_list 0 forklift_can_dep)
  list(LENGTH depend_list count)
  if(${count} EQUAL 1)
    # simple dependencies must only be find_package()-ed once
    if(NOT ${forklift_can_dep}_FOUND)
      find_package(${forklift_can_dep} REQUIRED NO_MODULE)
    endif()
  else()
    # dependencies with components must be find_package()-ed again
    list(REMOVE_AT depend_list 0)
    find_package(${forklift_can_dep} REQUIRED NO_MODULE ${depend_list})
  endif()
  _list_append_unique(forklift_can_INCLUDE_DIRS ${${forklift_can_dep}_INCLUDE_DIRS})

  # merge build configuration keywords with library names to correctly deduplicate
  _pack_libraries_with_build_configuration(forklift_can_LIBRARIES ${forklift_can_LIBRARIES})
  _pack_libraries_with_build_configuration(_libraries ${${forklift_can_dep}_LIBRARIES})
  _list_append_deduplicate(forklift_can_LIBRARIES ${_libraries})
  # undo build configuration keyword merging after deduplication
  _unpack_libraries_with_build_configuration(forklift_can_LIBRARIES ${forklift_can_LIBRARIES})

  _list_append_unique(forklift_can_LIBRARY_DIRS ${${forklift_can_dep}_LIBRARY_DIRS})
  _list_append_deduplicate(forklift_can_EXPORTED_TARGETS ${${forklift_can_dep}_EXPORTED_TARGETS})
endforeach()

set(pkg_cfg_extras "forklift_can-msg-extras.cmake")
foreach(extra ${pkg_cfg_extras})
  if(NOT IS_ABSOLUTE ${extra})
    set(extra ${forklift_can_DIR}/${extra})
  endif()
  include(${extra})
endforeach()
