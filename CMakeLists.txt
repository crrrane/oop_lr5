cmake_minimum_required(VERSION 3.10)

project(oop2 
    VERSION 1.0.0
    DESCRIPTION "Лабораторная работа 5"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17) 
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR})

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(demo 
    ${CMAKE_SOURCE_DIR}/block_memory_resource.cpp
    ${CMAKE_SOURCE_DIR}/main.cpp
)

include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(_test 
    ${CMAKE_SOURCE_DIR}/_test.cpp
    ${CMAKE_SOURCE_DIR}/block_memory_resource.cpp
)
target_link_libraries(_test PRIVATE gtest_main)
target_include_directories(_test PRIVATE ${INCLUDE_DIR})

include(GoogleTest)
gtest_discover_tests(_test)