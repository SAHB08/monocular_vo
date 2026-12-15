cmake_minimum_required(VERSION 3.10)
project(monocular_vo)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(test_opencv src/main.cpp)
target_link_libraries(test_opencv PRIVATE ${OpenCV_LIBS})
