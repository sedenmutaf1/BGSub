cmake_minimum_required(VERSION 3.10)
project(BGSub)

# If needed, specify OpenCV_DIR manually
# set(OpenCV_DIR /usr/local/lib/cmake/opencv4)

find_package(OpenCV REQUIRED)

add_executable(bgsub 
main.cpp
FrameDifferencing.cpp
RunningAverage.cpp
GaussianRunningAverage.cpp)
target_link_libraries(bgsub PRIVATE ${OpenCV_LIBS})
target_compile_features(bgsub PRIVATE cxx_std_11)
