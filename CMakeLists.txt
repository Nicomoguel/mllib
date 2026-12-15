cmake_minimum_required(VERSION 3.16)
project(mllib LANGUAGES CXX)

add_executable(matrix2d_tests tests/test.cpp)
target_compile_features(matrix2d_tests PRIVATE cxx_std_17)

enable_testing()
add_test(NAME matrix2d_tests COMMAND matrix2d_tests)