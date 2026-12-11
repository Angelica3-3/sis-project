cmake_minimum_required(VERSION 3.16)
project(sis CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

add_library(sis_core STATIC
  src/validator.cpp
  src/student_repository.cpp)
target_include_directories(sis_core PUBLIC include)
target_link_libraries(sis_core PUBLIC pqxx pq)

add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)

option(SIS_BUILD_TESTS "Build unit tests" OFF)
if(SIS_BUILD_TESTS)
  enable_testing()
  find_package(GTest REQUIRED)
  add_executable(unit_tests tests/test_validator.cpp)
  target_link_libraries(unit_tests PRIVATE sis_core GTest::gtest GTest::gtest_main)
  add_test(NAME unit_tests COMMAND unit_tests)
endif()
