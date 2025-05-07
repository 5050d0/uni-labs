cmake_minimum_required(VERSION 3.10)
project(lab3a C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories("src/")
include_directories("dop/")
include_directories("lib/")
file(GLOB SOURCES "src/*.c")
file(GLOB SOURCES2 "dop/*.c")
file(GLOB SOURCES3 "spd/*.c")

add_executable(runprog.a ${SOURCES})
add_executable(rundop.a ${SOURCES2})
add_executable(runspeedtest.a ${SOURCES3})
add_compile_options(-Wall -Wextra -Wpedantic -Werror -g -O0 )#-O3)

add_library(input SHARED lib/input.c)
add_library(table SHARED lib/tree.c)

target_link_libraries(runprog.a table input)
target_link_libraries(runspeedtest.a table input)
target_link_libraries(rundop.a table input)
