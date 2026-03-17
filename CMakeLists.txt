cmake_minimum_required(VERSION 4.1)
project(amiria)

set(CMAKE_CXX_STANDARD 20)

add_executable(amiria
        main.c
        shell.h
        shell.c
        custom_commands.c
)
