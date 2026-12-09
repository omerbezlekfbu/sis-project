cmake_minimum_required(VERSION 3.18)

project(sis
    VERSION 0.1.0
    DESCRIPTION "Student Information System"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# libpq (PostgreSQL C client library) is linked dynamically
find_package(PkgConfig REQUIRED)
pkg_check_modules(PQ REQUIRED IMPORTED_TARGET libpq)

# libpqxx (C++ wrapper around libpq) is linked STATICALLY.
# The shared libpqxx 7.10 on Ubuntu 26.04 crashes at program exit with
# "free(): double free detected" (a static object is destroyed twice).
find_path(PQXX_INCLUDE_DIR pqxx/pqxx REQUIRED)
find_library(PQXX_STATIC_LIB NAMES libpqxx.a REQUIRED)

add_executable(sis
    src/main.cpp
    src/config.cpp
)

target_include_directories(sis PRIVATE ${PROJECT_SOURCE_DIR}/include ${PQXX_INCLUDE_DIR})
target_compile_definitions(sis PRIVATE SIS_VERSION="${PROJECT_VERSION}")
target_compile_options(sis PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(sis PRIVATE ${PQXX_STATIC_LIB} PkgConfig::PQ)
