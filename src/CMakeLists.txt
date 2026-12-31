add_library(praxis
    praxis/worker/worker.cpp
)

target_include_directories(praxis
    PUBLIC
        "${PROJECT_SOURCE_DIR}/include"
)
