# ROS 1 catkin packages - 通过 catkin 自动查找
# 这些已经在 CMakeLists.txt 的 find_package(catkin ...) 中处理

# 查找非 ROS 的第三方库
find_package(Eigen3 REQUIRED)
find_package(PCL REQUIRED)
find_package(yaml-cpp REQUIRED)
find_package(Pangolin REQUIRED)
find_package(OpenGL REQUIRED)
# OpenCV 4 优先，如果没有则尝试 OpenCV 3
find_package(OpenCV 4 QUIET)
if(NOT OpenCV_FOUND)
    find_package(OpenCV 3 REQUIRED)
endif()
message(STATUS "OpenCV version: ${OpenCV_VERSION}")
message(STATUS "OpenCV include dirs: ${OpenCV_INCLUDE_DIRS}")

# glog 和 gflags - 使用 pkg-config 或直接链接
find_package(PkgConfig)
if(PKG_CONFIG_FOUND)
    pkg_check_modules(GLOG libglog)
    pkg_check_modules(GFLAGS gflags)
endif()

# 如果 pkg-config 没找到，尝试直接查找
if(NOT GLOG_FOUND)
    find_library(GLOG_LIBRARIES glog)
    find_path(GLOG_INCLUDE_DIRS glog/logging.h)
endif()

if(NOT GFLAGS_FOUND)
    find_library(GFLAGS_LIBRARIES gflags)
    find_path(GFLAGS_INCLUDE_DIRS gflags/gflags.h)
endif()

# OMP
find_package(OpenMP)
if (OPENMP_FOUND)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
endif ()

if (BUILD_WITH_MARCH_NATIVE)
    add_compile_options(-march=native)
else ()
    add_definitions(-std=c++17 -msse -msse2 -msse3 -msse4 -msse4.1 -msse4.2)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -msse -msse2 -msse3 -msse4 -msse4.1 -msse4.2")
endif ()

include_directories(
        ${catkin_INCLUDE_DIRS}
        ${OpenCV_INCLUDE_DIRS}
        ${PCL_INCLUDE_DIRS}
        ${EIGEN3_INCLUDE_DIRS}
        ${Boost_INCLUDE_DIRS}
        ${GLOG_INCLUDE_DIRS}
        ${GFLAGS_INCLUDE_DIRS}
        ${Pangolin_INCLUDE_DIRS}
        ${GLEW_INCLUDE_DIRS}
)

# OpenCV 4 的 include 目录可能需要手动添加
if(OpenCV_VERSION VERSION_GREATER_EQUAL "4.0")
    include_directories(/usr/include/opencv4)
endif()

include_directories(
        ${CMAKE_CURRENT_BINARY_DIR}/thirdparty/livox_ros_driver
)

include_directories(
        ${PROJECT_SOURCE_DIR}/src
        ${PROJECT_SOURCE_DIR}/thirdparty
)

set(third_party_libs
        ${catkin_LIBRARIES}
        ${PCL_LIBRARIES}
        ${OpenCV_LIBS}
        ${Pangolin_LIBRARIES}
        ${GLOG_LIBRARIES}
        ${GFLAGS_LIBRARIES}
        glog gflags
        ${yaml-cpp_LIBRARIES}
        tbb
)
