cmake_minimum_required(VERSION 3.12)
project(miniaccel_lab LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(new_multiaccel src/new_multiaccel.c)
