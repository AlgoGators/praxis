cmake_minimum_required(VERSION 3.28)

project(
    praxis
    DESCRIPTION "A C++23 quantitative trading application."
    LANGUAGES CXX
    VERSION 0.1.0
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(agxx CONFIG REQUIRED)

option(
    PRAXIS_BUILD_TESTS
    "
    Enable building tests and test infrastructure.
    Default: ${PROJECT_IS_TOP_LEVEL}. Values: { ON, OFF }.
    "
    ${PROJECT_IS_TOP_LEVEL}
)

option(
    PRAXIS_BUILD_APPS
    "
    Enable building applications.
    Default: ${PROJECT_IS_TOP_LEVEL}. Values: { ON, OFF }.
    "
    ${PROJECT_IS_TOP_LEVEL}
)

add_subdirectory(src)

if(PRAXIS_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(PRAXIS_BUILD_APPS)
    add_subdirectory(apps)
endif()
