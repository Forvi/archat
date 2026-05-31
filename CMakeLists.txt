cmake_minimum_required(VERSION 3.30)

set(CMAKE_CXX_COMPILER clang++)
set(CMAKE_C_COMPILER clang)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES ON) 

set(CMAKE_BUILD_TYPE Debug)

project(archat)

set(SRC
    src/main.cpp
    src/room.cpp 
    src/room.hpp
    src/session.cpp 
    src/session.hpp
    src/user.hpp
    src/utils.hpp
)

find_package(fmt CONFIG REQUIRED)
find_package(Boost CONFIG REQUIRED COMPONENTS system)

add_executable(archat ${SRC})
target_link_libraries(archat PRIVATE 
    fmt::fmt 
    Boost::headers
    Boost::system
)

# add pkg: vcpkg add port <pkg>
# sync: vcpkg sync
# init: cmake --preset default
# build: cmake --build build
