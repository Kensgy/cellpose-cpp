cmake_minimum_required(VERSION 3.10)
project(cyto3_cpp)

# find第三方库 openc/gflags
# 使用config 模式自动查找
find_package(OpenCV CONFIG REQUIRED)
find_package(gflags CONFIG REQUIRED)

# 自己编写的库
add_library(cyto3_cpp SHARED cyto3.h cyto3.cpp fill_voids.hpp)

# 声明使用 c++ 17
target_compile_features(cyto3_cpp PUBLIC cxx_std_17)

# 声明 onnx_runtime 库的位置
set(ONNXRUNTIME_ROOT_DIR /home/jeffershi/cellpose/lib/onnxruntime-linux-x64-1.20.1)

target_include_directories(
  cyto3_cpp SYSTEM PUBLIC 
  ${ONNXRUNTIME_ROOT_DIR}/include
)

# 根据操作系统版本声明不同的文件地址
if (APPLE)
  set(onnxruntime_lib ${ONNXRUNTIME_ROOT_DIR}/lib/libonnxruntime.dylib)
else()
  set(onnxruntime_lib ${ONNXRUNTIME_ROOT_DIR}/lib/libonnxruntime.so)
endif()

# 对目标库进行链接
target_link_libraries(
  cyto3_cpp PUBLIC
  ${onnxruntime_lib}
  ${OpenCV_LIBS}
  gflags
)

# 生成可执行文件
add_executable(cyto3_cpp_test test.cpp)
target_link_libraries(
  cyto3_cpp_test PRIVATE
  cyto3_cpp
)

