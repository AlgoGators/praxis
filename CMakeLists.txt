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
    AGXX_BUILD_APPS
    "Enable building applications. Default: ${PROJECT_IS_TOP_LEVEL}. Values: { ON, OFF }."
    ${PROJECT_IS_TOP_LEVEL}
)

add_subdirectory(praxis)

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

if(AGXX_BUILD_APPS)
    add_subdirectory(apps)
endif()
