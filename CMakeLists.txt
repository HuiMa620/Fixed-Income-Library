cmake_minimum_required(VERSION 3.20)
project(FixedIncomeLibrary VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Automatically find implementation files; exclude tests from the library.
file(GLOB_RECURSE FIXEDINCOME_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/*.cpp")
add_library(fixedincome ${FIXEDINCOME_SOURCES})
target_include_directories(fixedincome PUBLIC "${PROJECT_SOURCE_DIR}/include")

# Each test_*.cpp gets its own executable, so each has one main().
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/tests/test_*.cpp")
foreach(TEST_SOURCE IN LISTS TEST_SOURCES)
    get_filename_component(TEST_NAME "${TEST_SOURCE}" NAME_WE)
    add_executable(${TEST_NAME} "${TEST_SOURCE}")
    target_link_libraries(${TEST_NAME} PRIVATE fixedincome)
endforeach()
