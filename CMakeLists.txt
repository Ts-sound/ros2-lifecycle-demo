cmake_minimum_required(VERSION 3.8)

project(ros2_lifecycle_demo)

find_package(ament_cmake REQUIRED)

add_subdirectory(./lidar_node)

#
# Install launch files.
install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}
)
#
ament_package()