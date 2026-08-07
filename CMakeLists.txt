cmake_minimum_required(VERSION 3.20)

project(tcp_server)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(include)

add_executable(
        server

        src/main.cpp
        src/Server.cpp
        src/Connection.cpp
        )

add_executable(
        client

        client/main.cpp
        )
