add_library(agxx STATIC src/portfolio_runner.cpp)
add_library(agxx::agxx ALIAS agxx)

target_compile_features(agxx PUBLIC cxx_std_23)
target_include_directories(
    agxx
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_sources(
    agxx
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/include"
            FILES
                "${CMAKE_CURRENT_SOURCE_DIR}/include/agxx/portfolio_runner.hpp"
                "${CMAKE_CURRENT_SOURCE_DIR}/include/agxx/strategies/no_op_strategy.hpp"
)

install(
    TARGETS agxx
    EXPORT agxxTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    FILE_SET HEADERS
)
