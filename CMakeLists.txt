cmake_minimum_required(VERSION 3.16)
project(GrocerySystem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)

add_executable(grocery-system ${SOURCES})

target_include_directories(grocery-system PRIVATE ${CMAKE_SOURCE_DIR}/include)

target_compile_definitions(grocery-system PRIVATE
    DATA_DIR="${CMAKE_SOURCE_DIR}/data/")

if(MSVC)
    target_compile_options(grocery-system PRIVATE /W4)
else()
    target_compile_options(grocery-system PRIVATE -Wall -Wextra -Wpedantic)
endif()