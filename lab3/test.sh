#!/bin/bash
gcc -o runprog.a -Wpedantic -Wall -Wextra main.c input.c array.c interactive_array.c -g -O0
valgrind ./runprog.a
