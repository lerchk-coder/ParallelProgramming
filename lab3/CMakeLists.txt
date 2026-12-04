cmake_minimum_required(VERSION 3.18)
project(Lab3_MPI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(MPI REQUIRED)

add_executable(matrix_mpi src/main.cpp)
target_link_libraries(matrix_mpi PRIVATE MPI::MPI_CXX)