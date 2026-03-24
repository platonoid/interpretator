#pragma once
#include "AST/AST.hpp"
#include "Lexer/Lexer.hpp"

class Parser {
    Lexer lex_ = {""};
    RootAstNode root_;
    std::unique_ptr<ExprAST> ParseElement();
public:
    std::vector<std::unordered_map<std::string, Value>> values;
    std::ostream& os_;
    Parser(Lexer&& lex, std::ostream& os);

    std::unique_ptr<ExprAST> ParseExpression(int min_priority = 0);
    std::unique_ptr<IfAst> ParseIf();
    std::unique_ptr<AstNode> ParseWhile();
    std::unique_ptr<AstNode> ParseFor();

    bool IsEnd() const noexcept;

    std::unique_ptr<AstNode> ParseAll();

    void set_roots();
    Value eval(std::ostream& os);
};