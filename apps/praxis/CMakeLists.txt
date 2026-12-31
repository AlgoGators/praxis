add_executable(agxx_main main.cpp)

find_package(AWSSDK REQUIRED COMPONENTS aws-sdk-cpp-sqs)

target_link_libraries(agxx_main
    PRIVATE agxx::agxx
    PRIVATE AWS::aws-sdk-cpp-sqs
)
