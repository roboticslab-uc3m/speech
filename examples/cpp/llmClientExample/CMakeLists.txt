cmake_minimum_required(VERSION 3.19..3.28)

project(llmClientExample LANGUAGES CXX)

if(NOT YARP_FOUND)
    find_package(YARP 4.0 REQUIRED COMPONENTS os dev init)
endif()

add_executable(llmClientExample main.cpp)

target_link_libraries(llmClientExample YARP::YARP_os
                                       YARP::YARP_init
                                       YARP::YARP_dev)
