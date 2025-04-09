cmake_minimum_required(VERSION 3.10)
project(lab3a C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(USE_ITER "Use iterators ON/OFF")

include_directories("include/")
file(GLOB SOURCES "src/*.c")

add_executable(runprog.a ${SOURCES})
add_compile_options(-Wall -Wextra -Wpedantic -Werror)
if (USE_ITER)
  message(Using  iterators!)
  add_compile_definitions(USE_ITER)
endif()  

add_library(table SHARED libsrc/table.c libsrc/iter.c)
target_link_libraries(runprog.a table)
