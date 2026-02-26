cmake_minimum_required(VERSION 3.24)
project(pycharm-debug-threads)

include(FetchContent)
FetchContent_Declare(
    pybind11
    GIT_REPOSITORY https://github.com/pybind/pybind11
    GIT_TAG v3.0.2
    FIND_PACKAGE_ARGS CONFIG
)
set(PYBIND11_FINDPYTHON NEW)
FetchContent_MakeAvailable(pybind11)

add_executable(demo main.cpp)
target_compile_features(demo PRIVATE cxx_std_17)
target_link_libraries(demo PRIVATE pybind11::embed)
