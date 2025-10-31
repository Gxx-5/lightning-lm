cmake_minimum_required(VERSION 3.0.2)

project(lightning)

# Default to C++17
if (NOT CMAKE_CXX_STANDARD)
    set(CMAKE_CXX_STANDARD 17)
endif ()

# -------------------------------------------------------------
# 导入第三方库，同时做一些全局编译选项配置
add_definitions("-DPCL_NO_PRECOMPILE")

# Livox 支持已启用
add_definitions("-DUSE_LIVOX")
message(STATUS "Livox support ENABLED")

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC -fopenmp -fPIC -g")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS} -O2 -fopenmp -fPIC -g -ggdb")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS} -ggdb -g -fopenmp -fPIC -g")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fPIC -g")

if (CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif ()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

## Find catkin macros and libraries
find_package(catkin REQUIRED COMPONENTS
    roscpp
    rosbag
    std_msgs
    geometry_msgs
    sensor_msgs
    nav_msgs
    std_srvs
    tf
    pcl_conversions
    pcl_ros
    message_filters
    visualization_msgs
    message_generation
)

## Generate services
add_service_files(
    FILES
    SaveMap.srv
    LocCmd.srv
)

## Generate added messages and services
generate_messages(
    DEPENDENCIES
    std_msgs
    geometry_msgs
    sensor_msgs
    nav_msgs
)

###################################
## catkin specific configuration ##
###################################
catkin_package(
    CATKIN_DEPENDS
    roscpp
    rosbag
    std_msgs
    geometry_msgs
    sensor_msgs
    nav_msgs
    std_srvs
    tf
    pcl_conversions
    pcl_ros
    message_filters
    visualization_msgs
    message_runtime
)

include(cmake/packages.cmake)

include_directories(
    ${catkin_INCLUDE_DIRS}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Livox 消息定义
# if (USE_LIVOX)
#     add_subdirectory(thirdparty/livox_ros_driver)
# endif()

add_subdirectory(src)

install(DIRECTORY config
    DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}
)
