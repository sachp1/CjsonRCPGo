# JSON-RPC Bridge Library

## Overview
This repository contains a JSON-RPC bridge library implemented in C++ and Go. The library facilitates communication using the JSON-RPC protocol and provides methods for starting a server to handle JSON-RPC requests. It includes bindings to interact with the library from Go using Cgo.

## Features
- **JSON-RPC Server**: Implements a server that supports the JSON-RPC protocol.
- **Methods**:
  - `ping`: A simple method for testing connectivity.
  - `message/send`: Implements the A2A Protocol's `message/send` method as per the [A2A Protocol Specification](https://a2a-protocol.org/latest/specification/#711-messagesendparams-object).
- **Dynamic Library Loading**: Uses `dlopen` to load the shared library dynamically.

## Architecture Compatibility
The library is designed to be cross-platform and can be compiled for various architectures, including ARM. Ensure that the appropriate compiler and dependencies are available for the target architecture.

## File Structure
- `main.go`: Entry point for the Go application, which starts the JSON-RPC server.
- `bridge_wrapper.c` and `bridge_wrapper.h`: C wrapper for interacting with the JSON-RPC server.
- `cpp/jsonrpc_bridge.cpp`: C++ implementation of the JSON-RPC server.
- `libjsonrpc_bridge.dylib`: Shared library for the JSON-RPC bridge.
- `build.sh`: Script for building the project.

## Building and Running
1. **Build the Shared Library**:
   Use the provided `build.sh` script to compile the C++ code into a shared library.

2. **Run the Go Application**:
   Execute the Go application to start the JSON-RPC server.

   ```bash
   go run main.go
   ```

3. **Supported Methods**:
   - `ping`
   - `message/send`

## Prerequisites

Before building and running the project, ensure the following dependencies are installed:

1. **jsonrpccpp Library**:
   - Install the development package for `jsonrpccpp`:
     ```bash
     sudo apt update
     sudo apt install libjsonrpccpp-dev
     ```

2. **Compiler**:
   - Ensure `g++` is installed and supports C++11 or later.
     ```bash
     sudo apt install g++
     ```

3. **Go Language**:
   - Install Go if not already installed. Follow the instructions on the [official Go website](https://go.dev/dl/).

4. **Build Tools**:
   - Ensure `make` and other essential build tools are installed:
     ```bash
     sudo apt install build-essential
     ```

## Dependencies
- **C++**:
  - `jsonrpccpp` library
  - `jsoncpp` library
- **Go**:
  - Standard Go libraries

## Notes
- Ensure that the shared library (`libjsonrpc_bridge.dylib`) is available in the working directory when running the Go application.
- For ARM architecture, use an ARM-compatible compiler and ensure all dependencies are available for the target platform.

## License
This project is licensed under the MIT License.