cmake_minimum_required(VERSION 3.21)

project(
    Fly
    VERSION 0.1
    LANGUAGES C)

set(CMAKE_BUILD_TYPE Debug)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

file(GLOB_RECURSE fly_sources ./src/*.c)
file(GLOB_RECURSE fly_headers ./include/*.h)

include_directories(
    ./include
    ./../flic/include
)

link_libraries(flic)
add_executable(fly ${fly_sources} ${fly_headers})