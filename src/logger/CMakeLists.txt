add_library(logger_objects OBJECT
    Logger.cpp
    LoggerSocket.cpp
)

target_include_directories(logger_objects
    PUBLIC ${CMAKE_SOURCE_DIR}/include
)

find_package(Threads REQUIRED)
target_link_libraries(logger_objects PUBLIC Threads::Threads)

add_library(logger_static STATIC $<TARGET_OBJECTS:logger_objects>)
add_library(logger_shared SHARED $<TARGET_OBJECTS:logger_objects>)

target_include_directories(logger_static PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_include_directories(logger_shared PUBLIC ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(logger_static PUBLIC Threads::Threads)
target_link_libraries(logger_shared PUBLIC Threads::Threads)

set_target_properties(logger_static PROPERTIES OUTPUT_NAME "Logger")
set_target_properties(logger_shared PROPERTIES OUTPUT_NAME "Logger")