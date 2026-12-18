cmake_minimum_required(VERSION 3.18)

project(sis
    VERSION 1.0.1
    DESCRIPTION "Student Information System"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(SIS_BUILD_TESTS "Build the unit and integration tests (needs GoogleTest)" OFF)

# libpq (PostgreSQL C client library) is linked dynamically
find_package(PkgConfig REQUIRED)
pkg_check_modules(PQ REQUIRED IMPORTED_TARGET libpq)

# libpqxx (C++ wrapper around libpq) is linked STATICALLY.
# The shared libpqxx 7.10 on Ubuntu 26.04 crashes at program exit with
# "free(): double free detected" (a static object is destroyed twice).
find_path(PQXX_INCLUDE_DIR pqxx/pqxx REQUIRED)
find_library(PQXX_STATIC_LIB NAMES libpqxx.a REQUIRED)

set(SIS_WARNINGS -Wall -Wextra -Wpedantic)

# Core library: everything except main(), so the tests can use it too
add_library(sis_core STATIC
    src/cli.cpp
    src/config.cpp
    src/logger.cpp
    src/student_repository.cpp
    src/validation.cpp
)
target_include_directories(sis_core PUBLIC ${PROJECT_SOURCE_DIR}/include ${PQXX_INCLUDE_DIR})
target_compile_options(sis_core PRIVATE ${SIS_WARNINGS})
target_link_libraries(sis_core PUBLIC ${PQXX_STATIC_LIB} PkgConfig::PQ)

# Command-line program
add_executable(sis src/main.cpp)
target_compile_definitions(sis PRIVATE SIS_VERSION="${PROJECT_VERSION}")
target_compile_options(sis PRIVATE ${SIS_WARNINGS})
target_link_libraries(sis PRIVATE sis_core)

# Tests (enable with -DSIS_BUILD_TESTS=ON)
if(SIS_BUILD_TESTS)
    enable_testing()
    find_package(GTest REQUIRED)
    add_executable(sis_tests
        tests/test_cli.cpp
        tests/test_validation.cpp
        tests/test_repository.cpp
    )
    target_compile_options(sis_tests PRIVATE ${SIS_WARNINGS})
    target_link_libraries(sis_tests PRIVATE sis_core GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(sis_tests)
endif()
