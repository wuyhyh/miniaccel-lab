cmake_minimum_required(VERSION 3.12)
project(miniaccel_lab LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(new_multiaccel src/new_multiaccel.c)

# Each exercise has its own main(). Reload CMake after adding a source.
foreach(exercise IN ITEMS thread_test parallel_multiaccel)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/${exercise}.c")
        set(exercise_source "src/${exercise}.c")
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${exercise}.c")
        set(exercise_source "${exercise}.c")
    else()
        continue()
    endif()

    if(NOT TARGET Threads::Threads)
        set(THREADS_PREFER_PTHREAD_FLAG ON)
        find_package(Threads REQUIRED)
    endif()
    add_executable(${exercise} "${exercise_source}")
    target_link_libraries(${exercise} PRIVATE Threads::Threads)
endforeach()

include(CTest)
if(BUILD_TESTING AND UNIX)
    add_test(NAME serial_regression
        COMMAND sh "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_serial.sh")
    set_tests_properties(serial_regression PROPERTIES
        ENVIRONMENT "CC=${CMAKE_C_COMPILER}")
endif()
