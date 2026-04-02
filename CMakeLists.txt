cmake_minimum_required(VERSION 3.16)
project(V2XBeaconSimulator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

file(GLOB SOURCES "src/*.cpp")

add_executable(V2XBeaconSimulator ${SOURCES})

if(WIN32)
    target_link_libraries(V2XBeaconSimulator ws2_32)
endif()

