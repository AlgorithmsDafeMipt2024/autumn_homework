cmake_minimum_required(VERSION 3.10)

get_filename_component(PROJECT_NAME ${CMAKE_CURRENT_LIST_DIR} NAME)
string(REPLACE " " "_" PROJECT_NAME ${PROJECT_NAME})
project(${PROJECT_NAME} C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE source_list "src/*.cpp" "src/*.hpp")
file(GLOB_RECURSE main_source_list "src/main.cpp")
file(GLOB_RECURSE test_source_list "src/*.cpp")
file(GLOB_RECURSE test_list "src/*test.cpp")

list(REMOVE_ITEM test_source_list ${main_source_list})
list(REMOVE_ITEM source_list ${test_list})

include_directories(${PROJECT_NAME} PUBLIC src)

add_executable(${PROJECT_NAME} ${source_list})

# Locate GTest
enable_testing()
find_package(GTest REQUIRED)

include_directories(${GTEST_INCLUDE_DIRS})

find_library(UTILS_LIB
  NAMES Utils libUtils
  PATHS
    ${CMAKE_CURRENT_LIST_DIR}/..
    ${CMAKE_CURRENT_LIST_DIR}/../lib
    ${CMAKE_CURRENT_LIST_DIR}/../build
    ${CMAKE_CURRENT_LIST_DIR}/../lib/build
)

if(NOT UTILS_LIB)
  message(FATAL_ERROR "Utils library not found (libUtils.a/libUtils.so). Try building from repo root.")
endif()

target_link_libraries(${PROJECT_NAME} PUBLIC ${UTILS_LIB})

target_link_libraries(
  ${PROJECT_NAME}_tests
  GTest::gtest_main
  ${UTILS_LIB}
)

include(GoogleTest)
gtest_discover_tests(${PROJECT_NAME}_tests)
