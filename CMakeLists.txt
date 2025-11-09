cmake_minimum_required(VERSION 3.10)
project(LinuxSystemManagementSuite)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(lsms
    src/main.cpp
    src/ShellCommands.cpp
    src/FileExplorer.cpp
    src/SystemMonitor.cpp
    src/FileServer.cpp
    src/FileClient.cpp
)
