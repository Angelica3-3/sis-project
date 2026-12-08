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
