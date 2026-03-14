cmake_minimum_required(VERSION 4.1)
project(Lab3_MPI)

set(CMAKE_CXX_STANDARD 20)

set(MSMPI_INC "C:/Program Files (x86)/Microsoft SDKs/MPI/Include")
set(MSMPI_LIB "C:/Program Files (x86)/Microsoft SDKs/MPI/Lib/x64")

add_executable(Lab3_MPI main.cpp
        matrix_utils.h
        matrix_utils.cpp
        colors.h)

target_include_directories(Lab3_MPI PRIVATE ${MSMPI_INC})
target_link_libraries(Lab3_MPI PRIVATE "${MSMPI_LIB}/msmpi.lib")
