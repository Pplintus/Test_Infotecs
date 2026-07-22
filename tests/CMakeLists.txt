add_executable(logger_tests
    TestLogger.cpp
)

target_link_libraries(logger_tests
    PRIVATE logger_static
)