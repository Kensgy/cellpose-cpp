#!/bin/bash

./build/cyto3_cpp_test \
  -encoder "/home/jeffershi/cellpose-cpp/onnx/cyto3.onnx" \
  -image "/home/jeffershi/cellpose/SegmentationClass/001.png" \
  -diameter 30
