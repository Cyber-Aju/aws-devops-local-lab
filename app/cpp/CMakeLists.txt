cmake_minimum_required(VERSION 3.16)

project(devops_lab_app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    httplib
    GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
    GIT_TAG v0.18.3
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(httplib)

add_executable(devops_app src/main.cpp)

target_link_libraries(devops_app PRIVATE httplib::httplib)

target_compile_options(devops_app PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

