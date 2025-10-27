cmake_minimum_required(VERSION 3.21)

project(
    Flic
    VERSION 0.1
    LANGUAGES C)
    
set(CMAKE_BUILD_TYPE Debug)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

file(GLOB_RECURSE flic_sources ./*.c)
file(GLOB_RECURSE flic_headers ./*.h)

include_directories(
    ./include
)

add_library(flic ${flic_sources} ${flic_headers})