cmake_minimum_required(VERSION 3.16)
project(openvino_depth_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)
find_package(OpenVINO REQUIRED)

add_executable(depth_app
    src/main.cpp
    src/FPS.cpp
    src/DeepAnythingOV.cpp
)

target_include_directories(depth_app PRIVATE
    ${OpenCV_INCLUDE_DIRS}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(depth_app PRIVATE
    ${OpenCV_LIBS}
    openvino::runtime
)