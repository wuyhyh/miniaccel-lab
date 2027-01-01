cmake_minimum_required(VERSION 3.12)
project(miniaccel_lab LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(new_multiaccel src/new_multiaccel.c)

# Each exercise has its own main() and CLion run configuration.
set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
add_executable(thread_test src/thread_test.c)
target_link_libraries(thread_test PRIVATE Threads::Threads)
add_executable(parallel_multiaccel src/parallel_multiaccel.c)
target_link_libraries(parallel_multiaccel PRIVATE Threads::Threads)

include(CTest)
if(BUILD_TESTING AND UNIX)
    add_test(NAME serial_regression
        COMMAND sh "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_serial.sh")
    set_tests_properties(serial_regression PROPERTIES
        ENVIRONMENT "CC=${CMAKE_C_COMPILER}")
endif()
