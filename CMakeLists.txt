cmake_minimum_required(VERSION 3.21)

project(
    FlicAndFly
    VERSION 0.1
    LANGUAGES C)
    
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_subdirectory(flic)
add_subdirectory(fly)