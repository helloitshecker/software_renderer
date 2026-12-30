cmake_minimum_required(VERSION 3.16)

project(SoftwareRenderer)

set(CMAKE_C_STANDARD 23)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(${CMAKE_SOURCE_DIR}/Library)
include_directories(${CMAKE_SOURCE_DIR})

add_subdirectory(Library)

add_executable(SoftwareRenderer
    Binary/Main.cpp
)

target_link_libraries(SoftwareRenderer PRIVATE SRLib)

add_custom_target(run
    COMMAND SoftwareRenderer
    DEPENDS SoftwareRenderer
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)
