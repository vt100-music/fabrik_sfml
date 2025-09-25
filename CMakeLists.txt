cmake_minimum_required(VERSION 4.0)
project(fabrik_1)

set(CMAKE_CXX_STANDARD 20)

add_executable(fabrik_1 main.cpp
        EndEffector.cpp
        EndEffector.h
        Limb.cpp
        Limb.h)

include_directories(/usr/local/include)

find_package(SFML 3 COMPONENTS System Window Graphics Network Audio REQUIRED)
include_directories(${SFML_INCLUDE_DIRS})
target_link_libraries(fabrik_1 SFML::Graphics)