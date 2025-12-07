cmake_minimum_required(VERSION 3.15)
project(BLPtoPNG VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/external)

add_executable(blptopng
    src/main.cpp
    src/BLPReader.cpp
    src/DXTDecompressor.cpp
)

target_include_directories(blptopng PRIVATE include external)

if(MSVC)
    target_compile_options(blptopng PRIVATE /W4)
else()
    target_compile_options(blptopng PRIVATE -Wall -Wextra -Wpedantic)
endif()
