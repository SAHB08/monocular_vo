cmake_minimum_required(VERSION 3.10)
project(monocular_vo)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(test_opencv src/main.cpp src/dataset_loader.cpp)
target_include_directories(test_opencv PRIVATE include)
target_link_libraries(test_opencv PRIVATE ${OpenCV_LIBS})

add_executable(camera_demo src/camera_demo.cpp)
target_link_libraries(camera_demo PRIVATE ${OpenCV_LIBS})

add_executable(cube_demo src/cube_demo.cpp)
target_link_libraries(cube_demo PRIVATE ${OpenCV_LIBS})
