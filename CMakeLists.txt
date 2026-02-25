cmake_minimum_required(VERSION 4.2)
project(pycharm-debug-threads)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(Python3 3.13...<3.14 REQUIRED
    COMPONENTS Development.Embed Interpreter)

include(FetchContent)
FetchContent_Declare(
    pybind11
    GIT_REPOSITORY https://github.com/pybind/pybind11
    GIT_TAG v3.0.2
)
set(PYBIND11_NOPYTHON ON)
FetchContent_MakeAvailable(pybind11)

add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE Python3::Python pybind11::embed)