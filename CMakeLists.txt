cmake_minimum_required(VERSION 3.20)
project(ImageProcessing VERSION 1.0.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(LIB_SOURCES src/image.cpp src/filters.cpp src/edge_detector.cpp src/morphology.cpp src/transform.cpp)
add_library(imgproc STATIC ${LIB_SOURCES})
target_include_directories(imgproc PUBLIC include)

add_executable(demo examples/demo.cpp)
target_link_libraries(demo imgproc)

enable_testing()
add_executable(test_imgproc tests/test_imgproc.cpp)
target_link_libraries(test_imgproc imgproc)
add_test(NAME ImageTests COMMAND test_imgproc)
