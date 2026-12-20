cmake_minimum_required(VERSION 3.8)
project(executor_manager)

# -----------------------------
# Dependencies
# -----------------------------
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)
find_package(rclcpp_action REQUIRED)

find_package(executor_interfaces REQUIRED) 
find_package(supervisor_executor_interfaces REQUIRED)
find_package(navigation_manager REQUIRED)
find_package(hardware_manager REQUIRED)

# -----------------------------
# Executable
# -----------------------------
add_executable(executor_manager_node 
    src/executor_manager_node.cpp
    src/module_client/navigation_client.cpp
    src/module_client/hardware_client.cpp
    src/executor_server/executor_server.cpp
    src/execution_controller/execution_controller.cpp
    src/event_handler/event_handler.cpp
    )

target_include_directories(executor_manager_node PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

ament_target_dependencies(executor_manager_node 
  rclcpp
  rclcpp_action
  std_msgs
  std_srvs
  executor_interfaces
  supervisor_executor_interfaces
  hardware_manager
  navigation_manager
)

# -----------------------------
# Install
# -----------------------------
install(
  DIRECTORY include/
  DESTINATION include
)

install(
  TARGETS executor_manager_node
  DESTINATION lib/${PROJECT_NAME}
)
  
install(
  DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
