#!/bin/bash
set -e

BUILD_DIR=build
BUILD_TYPE=Release   # Debug / Release

mkdir -p ${BUILD_DIR}
cd ${BUILD_DIR}

cmake .. -DCMAKE_BUILD_TYPE=${BUILD_TYPE}
cmake --build . -j$(nproc)
