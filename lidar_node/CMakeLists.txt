cmake_minimum_required(VERSION 3.8)

find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(lifecycle_msgs REQUIRED)

# lidar_node
add_executable(lidar_node lidar_node.cpp)
ament_target_dependencies(lidar_node
  "rclcpp"
  "lifecycle_msgs"
  "rclcpp_lifecycle"
  "std_msgs"
)

install(TARGETS lidar_node
  DESTINATION lib/${PROJECT_NAME})

