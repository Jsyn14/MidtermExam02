cmake_minimum_required(VERSION 3.10)
project(MidtermExam02 VERSION 1.0)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(benchmark main.cpp)

add_executable(test_vector test_vector.cpp)

enable_testing()
add_test(NAME VectorTest COMMAND test_vector)
