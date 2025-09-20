#!/bin/bash
set -e

echo "Building jsonrpc_bridge.cpp..."

# Ensure cpp directory exists

# Copy the latest source file to cpp directory

# Compile the C++ code in the cpp directory
cd cpp
g++ -std=c++17 -fPIC -shared jsonrpc_bridge.cpp \
  -I/opt/homebrew/Cellar/libjson-rpc-cpp/1.4.1_4/include \
  -I/opt/homebrew/include \
  -L/opt/homebrew/lib \
  -ljsonrpccpp-server -ljsonrpccpp-common -ljsoncpp -lmicrohttpd -pthread \
  -o libjsonrpc_bridge.dylib

# Copy the shared library to the main directory
mv -f libjsonrpc_bridge.dylib ..

echo "Library built successfully: libjsonrpc_bridge.dylib"
