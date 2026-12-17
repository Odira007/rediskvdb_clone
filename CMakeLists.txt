cmake_minimum_required(VERSION 3.20)
project(learning_c C)

set(CMAKE_C_STANDARD 11)

add_executable(learning_c
        main.c
        learn.c
        kvdb/kvdb.c)
