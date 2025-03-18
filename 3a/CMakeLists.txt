cmake_minimum_required(VERSION 3.10)
project(lab3a C)

set(CMAKE_C_STANDART 23)

include_directories("include/")
file(GLOB SOURCES "src/*.c")

add_executable(runprog.a ${SOURCES})
add_compile_options(-Wall -Wextra -Wpedantic -Werror)

add_library(table SHARED libsrc/table.c)
target_link_libraries(runprog.a table)
