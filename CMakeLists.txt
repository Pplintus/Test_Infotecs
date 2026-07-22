cmake_minimum_required(VERSION 3.16)

set(PROJECT_NAME test_infotecs)
project(${PROJECT_NAME} VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

option(BUILD_STATIC_LIBS "Build static library" ON)
option(BUILD_SHARED_LIBS "Build shared library" ON)
option(BUILD_TESTS "Build unit tests" ON)

add_subdirectory(src/logger)
add_subdirectory(apps/console_app)

if(BUILD_TESTS)
    add_subdirectory(tests)
endif()

# stats_app пока не подключаем Ч вернЄмс€ к нему, если останетс€ врем€