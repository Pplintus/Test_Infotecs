add_executable(console_app
    main.cpp
)

target_link_libraries(console_app
    PRIVATE logger_static
)