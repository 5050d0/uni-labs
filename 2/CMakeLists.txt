cmake_minimum_required(VERSION 3.10)
project(lab2 C)

set(CMAKE_C_STANDARD 11)

set(STACK_TYPE "LIST" CACHE STRING "Stack impl type (VEC or LIST)")
set(LIB_TYPE "LIST" CACHE STRING "Stack lib type (STAT or DYN)")


include_directories("include/")
file(GLOB SOURCES "src/*.c")

add_executable(runprog.a ${SOURCES})
target_compile_options(runprog.a PRIVATE -Wall -Wextra -Wpedantic -Werror)

if(STACK_TYPE STREQUAL "VEC")
    message(STATUS "Using vec impl of stack")
    set(STACK_SRC libsrc/stack_vec.c)
else()
    message(STATUS "Using list impl of stack")
    set(STACK_SRC libsrc/stack_list.c)
endif()

if(LIB_TYPE STREQUAL "DYN")
    message(STATUS "Using dynamic stack libs")
    add_library(stack SHARED ${STACK_SRC})
else()
    message(STATUS "Using static stack libs")
    add_library(stack STATIC ${STACK_SRC})
endif()

target_link_libraries(runprog.a stack)
