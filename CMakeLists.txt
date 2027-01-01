cmake_minimum_required(VERSION 3.12)
project(miniaccel_lab LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(serial_accel STATIC src/new_multiaccel.c)
target_include_directories(serial_accel PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(new_multiaccel examples/new_multiaccel_demo.c)
target_link_libraries(new_multiaccel PRIVATE serial_accel)

# The thread exercise is independent of the serial implementation.
set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
add_executable(thread_test src/thread_test.c)
target_link_libraries(thread_test PRIVATE Threads::Threads)

# The parallel implementation is a draft. Build it explicitly when working on it.
option(BUILD_PARALLEL_DRAFT "Build the unfinished parallel exercise" OFF)
if(BUILD_PARALLEL_DRAFT)
    add_executable(parallel_multiaccel src/parallel_multiaccel.c)
    target_link_libraries(parallel_multiaccel PRIVATE Threads::Threads)
endif()

include(CTest)
if(BUILD_TESTING AND UNIX)
    add_test(NAME serial_regression
        COMMAND sh "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_serial.sh")
    set_tests_properties(serial_regression PROPERTIES
        ENVIRONMENT "CC=${CMAKE_C_COMPILER}")
endif()
