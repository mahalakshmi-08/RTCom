cmake_minimum_required(VERSION 3.10)
project(RTCom)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

include_directories(include)

add_executable(rtcom_server src/main_server.cpp src/Server.cpp src/Protocol.cpp src/Utils.cpp)
target_link_libraries(rtcom_server pthread)

add_executable(rtcom_client src/main_client.cpp src/Client.cpp src/Protocol.cpp src/Utils.cpp)
target_link_libraries(rtcom_client pthread)