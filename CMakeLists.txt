cmake_minimum_required(VERSION 3.28)

project(
    agxx
    DESCRIPTION "C++ strategy and portfolio runner library"
    LANGUAGES CXX
    VERSION 0.1.0
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(
    AGXX_BUILD_TESTS
    "Enable building tests and test infrastructure. Default: ${PROJECT_IS_TOP_LEVEL}. Values: { ON, OFF }."
    ${PROJECT_IS_TOP_LEVEL}
)
option(
    AGXX_BUILD_EXAMPLES
    "Enable building examples. Default: ${PROJECT_IS_TOP_LEVEL}. Values: { ON, OFF }."
    ${PROJECT_IS_TOP_LEVEL}
)

add_library(agxx INTERFACE)
add_library(agxx::agxx ALIAS agxx)
target_compile_features(agxx INTERFACE cxx_std_23)
target_sources(
    agxx
    INTERFACE
        FILE_SET HEADERS
            BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/include"
            FILES
                "${CMAKE_CURRENT_SOURCE_DIR}/include/agxx/portfolio_runner.hpp"
                "${CMAKE_CURRENT_SOURCE_DIR}/include/agxx/mock_adapters.hpp"
                "${CMAKE_CURRENT_SOURCE_DIR}/include/agxx/strategies/no_op_strategy.hpp"
)

install(
    TARGETS agxx
    EXPORT agxxTargets
    FILE_SET HEADERS
)
install(
    EXPORT agxxTargets
    FILE agxxTargets.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/agxx
    NAMESPACE agxx::
)

configure_package_config_file(
    "cmake/agxxConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/agxxConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/agxx
)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/agxxConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/agxxConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/agxxConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/agxx
)

if(AGXX_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(AGXX_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
