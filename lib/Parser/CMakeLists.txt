add_library(parser Parser.hpp Parser.cpp)
target_link_libraries(parser PRIVATE ast lexer)
target_include_directories(parser PUBLIC ${PROJECT_SOURCE_DIR})
