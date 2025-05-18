cmake_minimum_required(VERSION 3.10)
project(lab3a C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories("src/")
include_directories("dop/")
include_directories("lib/")
file(GLOB SOURCES "src/*.c")
file(GLOB SOURCES2 "dop/*.c")

add_executable(runprog.a ${SOURCES})
add_executable(rundop.a ${SOURCES2})
add_compile_options(-Wall -Wextra -Wpedantic  -g -O0 )#-O3)

add_library(input SHARED lib/input.c)
add_library(graph SHARED lib/graph.c)
add_library(queue SHARED lib/queue.c)
add_library(tree SHARED lib/tree.c)

target_link_libraries(graph queue tree)
target_link_libraries(runprog.a graph input)
target_link_libraries(rundop.a graph input)
