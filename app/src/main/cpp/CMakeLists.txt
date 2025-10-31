cmake_minimum_required(VERSION 3.4.1)
project(native-lib)
set(CMAKE_CXX_STANDARD 14)

# If you put OpenCV Android SDK at project root OpenCV-android-sdk, uncomment and adjust these lines:
# set(OpenCV_DIR "${CMAKE_SOURCE_DIR}/../../../../OpenCV-android-sdk/sdk/native/jni")
# find_package(OpenCV REQUIRED)
# include_directories(${OpenCV_INCLUDE_DIRS})
# target_link_libraries(native-lib ${OpenCV_LIBS} ${log-lib})

add_library(native-lib SHARED native-lib.cpp)
find_library(log-lib log)
target_link_libraries(native-lib ${log-lib})