add_library(ast AST.hpp AST.cpp)

target_link_libraries(ast PRIVATE lexer)
target_include_directories(ast PUBLIC ${PROJECT_SOURCE_DIR})