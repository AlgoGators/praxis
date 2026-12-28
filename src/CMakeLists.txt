add_library(agxx STATIC praxis/src/portfolio_runner.cpp)
add_library(agxx::agxx ALIAS agxx)

target_compile_features(agxx PUBLIC cxx_std_23)
target_include_directories(
    agxx
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_sources(
    agxx
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS "${PROJECT_SOURCE_DIR}/include"
            FILES
                "${PROJECT_SOURCE_DIR}/include/agxx-temp/portfolio_runner.hpp"
                "${PROJECT_SOURCE_DIR}/include/agxx-temp/strategies/no_op_strategy.hpp"
)

install(
    TARGETS agxx
    EXPORT agxxTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    FILE_SET HEADERS
)
