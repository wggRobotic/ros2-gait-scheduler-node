cmake_minimum_required(VERSION 3.8)
project(gait_scheduler)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(quadruped_interfaces REQUIRED)

file(GLOB_RECURSE src src/*.cpp)
add_executable(gait_scheduler_node ${src})
target_include_directories(gait_scheduler_node PRIVATE include)

ament_target_dependencies(gait_scheduler_node
  rclcpp
  std_msgs
  geometry_msgs
  quadruped_interfaces
)

install(TARGETS
  gait_scheduler_node
  DESTINATION lib/${PROJECT_NAME})

ament_package()
