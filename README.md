# ros2_lifecycle_demo

ros2 lifecycle demo .

## build

colcon build --packages-select ros2_lifecycle_demo

## run

ros2 run ros2_lifecycle_demo lidar_node

## test

ros2 lifecycle list /lidar_node

ros2 lifecycle get /lidar_node

ros2 lifecycle set /lidar_node configure

ros2 lifecycle set /lidar_node activate

ros2 lifecycle set /lidar_node deactivate

ros2 lifecycle set /lidar_node cleanup

ros2 lifecycle set /lidar_node shutdown
