cmake_minimum_required(VERSION 3.10)
project(turtle_control)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 依赖声明
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(turtlesim_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)

# 生成自定义消息与服务
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/RobotState.msg"
  "srv/DeliveryOrder.srv"
  DEPENDENCIES geometry_msgs
)

# 1. 海龟画圆
add_executable(turtle_circle src/turtle_circle.cpp)
target_include_directories(turtle_circle PUBLIC
  ${rclcpp_INCLUDE_DIRS} ${geometry_msgs_INCLUDE_DIRS} /opt/ros/lyrical/include)
target_link_libraries(turtle_circle ${rclcpp_LIBRARIES} ${geometry_msgs_LIBRARIES})

# 2. 位姿订阅
add_executable(turtle_pose_sub src/turtle_pose_sub.cpp)
target_include_directories(turtle_pose_sub PUBLIC
  ${rclcpp_INCLUDE_DIRS} ${turtlesim_msgs_INCLUDE_DIRS} /opt/ros/lyrical/include)
target_link_libraries(turtle_pose_sub ${rclcpp_LIBRARIES} ${turtlesim_msgs_LIBRARIES})

# 3. 状态发布
add_executable(robot_state_pub src/robot_state_pub.cpp)
target_include_directories(robot_state_pub PUBLIC
  ${rclcpp_INCLUDE_DIRS} /opt/ros/lyrical/include
  ${CMAKE_CURRENT_BINARY_DIR}/rosidl_generator_cpp)
target_link_libraries(robot_state_pub
  ${rclcpp_LIBRARIES}
  ${PROJECT_NAME}__rosidl_generator_cpp
  ${PROJECT_NAME}__rosidl_typesupport_cpp)

# 4. 状态订阅
add_executable(robot_state_sub src/robot_state_sub.cpp)
target_include_directories(robot_state_sub PUBLIC
  ${rclcpp_INCLUDE_DIRS} /opt/ros/lyrical/include
  ${CMAKE_CURRENT_BINARY_DIR}/rosidl_generator_cpp)
target_link_libraries(robot_state_sub
  ${rclcpp_LIBRARIES}
  ${PROJECT_NAME}__rosidl_generator_cpp
  ${PROJECT_NAME}__rosidl_typesupport_cpp)

# 5. 参数演示
add_executable(param_demo src/param_demo.cpp)
target_include_directories(param_demo PUBLIC
  ${rclcpp_INCLUDE_DIRS} /opt/ros/lyrical/include)
target_link_libraries(param_demo ${rclcpp_LIBRARIES})

# 6. 动态TF发布
add_executable(odom_tf_pub src/odom_tf_pub.cpp)
target_include_directories(odom_tf_pub PUBLIC
  ${rclcpp_INCLUDE_DIRS} ${tf2_INCLUDE_DIRS} ${tf2_ros_INCLUDE_DIRS} /opt/ros/lyrical/include)
target_link_libraries(odom_tf_pub ${rclcpp_LIBRARIES} ${tf2_LIBRARIES} ${tf2_ros_LIBRARIES})

# 7. TF查询
add_executable(tf_lookup_demo src/tf_lookup_demo.cpp)
target_include_directories(tf_lookup_demo PUBLIC
  ${rclcpp_INCLUDE_DIRS} ${tf2_INCLUDE_DIRS} ${tf2_ros_INCLUDE_DIRS} ${tf2_geometry_msgs_INCLUDE_DIRS} /opt/ros/lyrical/include)
target_link_libraries(tf_lookup_demo
  ${rclcpp_LIBRARIES} ${tf2_LIBRARIES} ${tf2_ros_LIBRARIES} ${tf2_geometry_msgs_LIBRARIES})

# 8. 配送调度节点
add_executable(delivery_planner src/delivery_planner.cpp)
target_include_directories(delivery_planner PUBLIC
  ${rclcpp_INCLUDE_DIRS} ${geometry_msgs_INCLUDE_DIRS} ${nav_msgs_INCLUDE_DIRS}
  /opt/ros/lyrical/include ${CMAKE_CURRENT_BINARY_DIR}/rosidl_generator_cpp)
target_link_libraries(delivery_planner
  ${rclcpp_LIBRARIES} ${geometry_msgs_LIBRARIES} ${nav_msgs_LIBRARIES}
  ${PROJECT_NAME}__rosidl_generator_cpp
  ${PROJECT_NAME}__rosidl_typesupport_cpp)

# 9. 机器人仿真节点（含小车可视化Marker）
add_executable(robot_sim src/robot_sim.cpp)
target_include_directories(robot_sim PUBLIC
  ${rclcpp_INCLUDE_DIRS}
  ${geometry_msgs_INCLUDE_DIRS}
  ${nav_msgs_INCLUDE_DIRS}
  ${tf2_INCLUDE_DIRS}
  ${tf2_ros_INCLUDE_DIRS}
  ${visualization_msgs_INCLUDE_DIRS}
  /opt/ros/lyrical/include
)
target_link_libraries(robot_sim
  ${rclcpp_LIBRARIES}
  ${geometry_msgs_LIBRARIES}
  ${nav_msgs_LIBRARIES}
  ${tf2_LIBRARIES}
  ${tf2_ros_LIBRARIES}
  ${visualization_msgs_LIBRARIES}
)

# 安装可执行文件
install(TARGETS
  turtle_circle turtle_pose_sub robot_state_pub robot_state_sub
  param_demo odom_tf_pub tf_lookup_demo delivery_planner robot_sim
  DESTINATION lib/${PROJECT_NAME}
)

# 安装launch与urdf
install(DIRECTORY launch DESTINATION share/${PROJECT_NAME})
install(DIRECTORY urdf DESTINATION share/${PROJECT_NAME})

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
