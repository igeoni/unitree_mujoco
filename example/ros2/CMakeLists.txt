cmake_minimum_required(VERSION 3.5)
project(stand_go2)

# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

include_directories(include)
link_directories(src)

set (
  DEPENDENCY_LIST
  unitree_go
  rclcpp
  std_msgs
)

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(unitree_go REQUIRED)
find_package(unitree_api REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(rosbag2_cpp REQUIRED)

# unitree_sdk2 (DDS) — adjust path if installed elsewhere
set(UNITREE_SDK2_PATH "/home/igeoni/dev/unitree_sdk2")
find_library(UNITREE_SDK2_LIB unitree_sdk2
    PATHS ${UNITREE_SDK2_PATH}/lib/x86_64
          ${UNITREE_SDK2_PATH}/lib/aarch64
    NO_DEFAULT_PATH)
find_library(DDSC_LIB ddsc PATHS ${UNITREE_SDK2_PATH}/thirdparty/dds/cyclonedds/lib NO_DEFAULT_PATH)
find_library(DDSCXX_LIB ddscxx PATHS ${UNITREE_SDK2_PATH}/thirdparty/dds/cyclonedds/lib NO_DEFAULT_PATH)

add_executable(stand_go2 src/stand_go2.cpp src/motor_crc.cpp)
ament_target_dependencies(stand_go2 ${DEPENDENCY_LIST})

add_executable(g1_imu_publisher src/g1_imu_publisher.cpp)
target_include_directories(g1_imu_publisher PRIVATE
    ${UNITREE_SDK2_PATH}/include
    ${UNITREE_SDK2_PATH}/thirdparty/dds/cyclonedds/include)
target_link_libraries(g1_imu_publisher
    ${UNITREE_SDK2_LIB} ${DDSC_LIB} ${DDSCXX_LIB} pthread)
ament_target_dependencies(g1_imu_publisher rclcpp sensor_msgs)

install(TARGETS
        stand_go2
        g1_imu_publisher
        ${PROJECT_NAME})


if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # uncomment the line when a copyright and license is not present in all source files
  #set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # uncomment the line when this package is not in a git repo
  #set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
