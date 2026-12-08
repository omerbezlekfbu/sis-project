cmake_minimum_required(VERSION 3.16)

project(sis
    VERSION 0.1.0
    DESCRIPTION "Student Information System"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# libpqxx (C++ client library for PostgreSQL) is found through pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

add_executable(sis
    src/main.cpp
    src/config.cpp
)

target_include_directories(sis PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_compile_definitions(sis PRIVATE SIS_VERSION="${PROJECT_VERSION}")
target_compile_options(sis PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(sis PRIVATE PkgConfig::PQXX)
