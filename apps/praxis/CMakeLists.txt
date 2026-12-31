find_package(AWSSDK REQUIRED COMPONENTS aws-sdk-cpp-sqs)

add_executable(agxx_main
    main.cpp
    aws/sdk_runtime.cpp
    aws/sqs_message_queue.cpp
)

target_include_directories(agxx_main
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/aws"
)

target_link_libraries(agxx_main
    PRIVATE agxx::agxx
    PRIVATE praxis
    PRIVATE AWS::aws-sdk-cpp-sqs
)
