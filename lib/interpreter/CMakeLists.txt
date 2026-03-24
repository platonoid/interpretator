add_library(interpreter interpreter.h interpreter.cpp)

target_link_libraries(interpreter PRIVATE parser)
target_include_directories(interpreter PUBLIC ${PROJECT_SOURCE_DIR})