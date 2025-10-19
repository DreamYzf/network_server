cmake_minimum_required(VERSION 3.10)
project(NetworkServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含头文件路径
include_directories(include)

# 查找源文件
file(GLOB SOURCES src/*.cpp)

# 生成可执行文件
add_executable(server ${SOURCES})

# 链接线程库
target_link_libraries(server pthread)

