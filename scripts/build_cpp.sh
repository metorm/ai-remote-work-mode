#!/bin/bash
set -euo pipefail

PROJECT_DIR="/root/remoteAITest/projects/cpp_test"
BUILD_DIR="$PROJECT_DIR/build"

echo "========== C++ CMake Build & Run =========="
echo "Project : $PROJECT_DIR"
echo

echo "--- CMake Version ---"
cmake --version | head -1

echo "--- Ninja Version ---"
ninja --version

echo "--- g++ Version ---"
g++ --version | head -1

echo
echo "--- Configuring ---"
rm -rf "$BUILD_DIR"
cmake -S "$PROJECT_DIR" -B "$BUILD_DIR" -G Ninja -DCMAKE_BUILD_TYPE=Release

echo
echo "--- Building ---"
cmake --build "$BUILD_DIR" -- -v

echo
echo "--- Running ---"
"$BUILD_DIR/cpp_test"

echo
echo "========== Done =========="
