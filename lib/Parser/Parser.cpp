#include "Parser.hpp"

std::unique_ptr<ExprAST> set_function(std::string&&, Lexer& lex, Parser& parser) {
    lex.NextToken();
    auto curr_token = lex.get_token();
    std::vector<std::string> args;
    
    if (curr_token.name_ == Types::LeftBoarder) {
        lex.NextToken();
        curr_token = lex.get_token();
        while (curr_token.name_ != Types::RightBoarder) {
            std::string el = curr_token.value_;
            args.push_back(el);
            lex.NextToken();
            curr_token = lex.get_token();
            if (curr_token.name_ == Types::Comma) {
                lex.NextToken();
                curr_token = lex.get_token();
            }
        }
        lex.NextToken();
        curr_token = lex.get_token();
    } else {
        throw std::runtime_error{"no ( after function"};
    }
    std::vector<std::unique_ptr<AstNode>> body;
    while (curr_token.name_ != Types::FuncEnd) {
        if (curr_token.name_ == Types::FuncStart) {
            auto nested_func = parser.ParseAll();
            if (nested_func) {
                body.push_back(std::move(nested_func));
            }
        } else {
            auto expr = parser.ParseAll();
            if (expr) {
                body.push_back(std::move(expr));
            }
        }
        curr_token = lex.get_token();
        if (curr_token.name_ == Types::Comma) {
            lex.NextToken();
            curr_token = lex.get_token();
        }
    }
    lex.NextToken();
    return std::make_unique<FuncAst>(std::move(args), std::move(body));
}

std::unique_ptr<ExprAST> set_funcword(std::string&& func_name, Lexer& lex, Parser& parser) {
    lex.NextToken();
    if (lex.get_token().name_ != Types::LeftBoarder) {
        throw std::runtime_error("no ( after function");
    }
    lex.NextToken();
    auto curr_token = lex.get_token();
    std::vector<std::unique_ptr<ExprAST>> values;
    while (curr_token.name_ != Types::RightBoarder) {
        auto expr = parser.ParseExpression();
        values.push_back(std::move(expr));
        curr_token = lex.get_token();
        if (curr_token.name_ == Types::Comma) {
            lex.NextToken();
            curr_token = lex.get_token();
        }
    }
    lex.NextToken();
    return std::make_unique<CallAst>(func_name, std::move(values));
}

std::unique_ptr<ExprAST> set_array(std::string&& value, Lexer& lex, Parser& parser) {
    lex.NextToken();
    auto curr_token = lex.get_token();
    std::vector<std::shared_ptr<ExprAST>> values;
    while (curr_token.name_ != Types::ArrayEnd) {
        auto expr = parser.ParseExpression();
        if (expr != nullptr) {
            values.push_back(std::move(expr));
        }
        curr_token = lex.get_token(); 
        if (curr_token.name_ == Types::Comma) {
            lex.NextToken();
            curr_token = lex.get_token();
        }
    }
    lex.NextToken();
    return std::make_unique<ArrayAst>(std::move(values));
}

inline std::unordered_map<Types, std::function<std::unique_ptr<ExprAST>(std::string, Lexer&, Parser&)>> tokens {
    {Types::Num, [](std::string&& value, Lexer& lex, Parser& parser) {
            lex.NextToken();
            return std::make_unique<NumAst>(std::move(value));}},
    {Types::Null, [](std::string&& value, Lexer& lex, Parser& parser) {
        lex.NextToken();
        return std::make_unique<NullAst>();}},
    {Types::Null, [](std::string&& value, Lexer& lex, Parser& parser) {
        lex.NextToken();
        return std::make_unique<NullAst>();}},
    {Types::Break, [](std::string&& value, Lexer& lex, Parser& parser) {
        lex.NextToken();
        return std::make_unique<BreakAst>();}},
    {Types::Continue, [](std::string&& value, Lexer& lex, Parser& parser) {
        lex.NextToken();
        return std::make_unique<ContinueAst>();}},
    {Types::Return, [](std::string&& value, Lexer& lex, Parser& parser) {
        lex.NextToken();
        return std::make_unique<ReturnAst>(std::move(parser.ParseExpression()));}},
    {Types::String, [](std::string&& value, Lexer& lex, Parser& parser) {
        lex.NextToken();
        return std::make_unique<StringAst>(std::move(value));}},
    {Types::LeftBoarder, [](std::string&& value, Lexer& lex, Parser& parser) {
        lex.NextToken(); 
        auto expr = parser.ParseExpression();
        lex.NextToken();
        return std::make_unique<ReturnAst>(std::move(expr));}},
    {Types::Variable, [](std::string&& value, Lexer& lex, Parser& parser) {
        lex.NextToken();
        return std::make_unique<VariableAst>(std::move(value));}},
    {Types::FuncStart, &set_function},
    {Types::FuncWord, &set_funcword},
    {Types::ArrayStart, &set_array}
};

std::unique_ptr<ExprAST> Parser::ParseElement() {
    auto curr_token = lex_.get_token();
    if (oper_types.find(curr_token.value_) != oper_types.end()) {
        lex_.NextToken();
        auto operand = ParseExpression();
        return std::make_unique<LeftUnaryOpAst>(oper_types[curr_token.value_], std::move(operand));
    }
    if (tokens.find(curr_token.name_) != tokens.end()) {
        return tokens[curr_token.name_](curr_token.value_, lex_, *this);
    }
    lex_.NextToken();
    return nullptr;
}

Parser::Parser(Lexer&& lex, std::ostream& os) : lex_(std::move(lex)), os_(os) {
    values.emplace_back();
}
   
std::unique_ptr<ExprAST> Parser::ParseExpression(int min_priority) {
    auto first_value = ParseElement();
    while (true && first_value) {
        auto curr_token = lex_.get_token();
        int priority = 0;
        if (curr_token.name_ == Types::Index) {
            first_value = std::make_unique<IndexOpAst>(std::move(curr_token.value_), std::move(first_value));
            lex_.NextToken();
            while (lex_.get_token().name_ == Types::Index) {
                curr_token = lex_.get_token();
                first_value = std::make_unique<IndexOpAst>(std::move(curr_token.value_), std::move(first_value));
                lex_.NextToken();
            }
        }  
        curr_token = lex_.get_token();
        if (curr_token.name_ == Types::LeftBoarder) {
            auto* var = dynamic_cast<VariableAst*>(first_value.get());
            lex_.NextToken();
            std::vector<std::unique_ptr<ExprAST>> args;
            while (lex_.get_token().name_ != Types::RightBoarder) {
                auto expr = ParseExpression();
                if (expr) {
                    args.push_back(std::move(expr));
                }
                if (curr_token.name_ == Types::Comma) {
                    lex_.NextToken();
                }
            }
            lex_.NextToken();
            first_value = std::make_unique<CallAst>(std::move(first_value), std::move(args));
        }
        if ((Types::Oper <= curr_token.name_ && curr_token.name_ <= Types::Or) &&
            lex_.get_priority(curr_token.value_) >= min_priority) {
                priority = lex_.get_priority(curr_token.value_);
        } else {
            break;
        }    

        lex_.NextToken();
        if (curr_token.name_ != Types::Assign) {
            priority = priority + 1;
        }
        auto second_value = ParseExpression(priority);
        first_value = std::make_unique<BinaryOPAst>(std::move(curr_token.name_), std::move(first_value), std::move(second_value));
    }
    return first_value;
}

std::unique_ptr<IfAst> Parser::ParseIf() {
    lex_.NextToken();
    auto cond = ParseExpression();
    auto curr_token = lex_.get_token();
    if (curr_token.name_ != Types::Then) throw std::runtime_error{"bad syntaxis"};
    lex_.NextToken();
    curr_token = lex_.get_token();
    std::vector<std::unique_ptr<AstNode>> body;
    while (curr_token.name_ != Types::ElseIfStart
            && curr_token.name_ != Types::ElseStart 
                && curr_token.name_ != Types::IfEnd) {
        auto element = ParseAll(); 
        if (element) {
            body.push_back(std::move(element));
        }
        curr_token = lex_.get_token();
        while (curr_token.name_ == Types::EndOfLine) {
            lex_.NextToken();
            curr_token = lex_.get_token();
        }
    }
    std::vector<std::unique_ptr<AstNode>> else_ifs;
    std::vector<std::unique_ptr<AstNode>> else_body;
    while (curr_token.name_ == Types::ElseIfStart) {
        lex_.NextToken();
        auto elseif_cond = ParseExpression();
        curr_token = lex_.get_token();
        if (curr_token.name_ != Types::Then) throw std::runtime_error{"bad syntaxis"};
        std::vector<std::unique_ptr<AstNode>> elseif_body;
        lex_.NextToken();
        curr_token = lex_.get_token();
        while (curr_token.name_ != Types::ElseIfStart &&
            curr_token.name_ != Types::ElseStart &&
            curr_token.name_ != Types::IfEnd) {
            auto element = ParseAll();
            if (element) {
                elseif_body.push_back(std::move(element));
            }
            curr_token = lex_.get_token();
            while (curr_token.name_ == Types::EndOfLine) {
                lex_.NextToken();
                curr_token = lex_.get_token();
            }
        }
        else_ifs.push_back(std::make_unique<IfAst>(std::move(elseif_cond), std::move(elseif_body),
        std::vector<std::unique_ptr<AstNode>>{}, std::vector<std::unique_ptr<AstNode>>{}));
    }
    if (curr_token.name_ == Types::ElseStart) {
        lex_.NextToken();
        curr_token = lex_.get_token();
        while (curr_token.name_ != Types::IfEnd) {
            auto element = ParseAll();
            if (element) {
                else_body.push_back(std::move(element));
            }
            curr_token = lex_.get_token();
            while (curr_token.name_ == Types::EndOfLine) {
                lex_.NextToken();
                curr_token = lex_.get_token();
            }
        }
    }

    lex_.NextToken();
    return std::make_unique<IfAst>(std::move(cond), std::move(body),
        std::move(else_ifs), std::move(else_body));
}

std::unique_ptr<AstNode> Parser::ParseWhile() {
    lex_.NextToken();
    auto curr_token = lex_.get_token();
    auto cond = ParseExpression();
    std::vector<std::unique_ptr<AstNode>> args;
    while (curr_token.name_ != Types::WhileEnd) {
        while (curr_token.name_ == Types::EndOfLine) {
            lex_.NextToken();
            curr_token = lex_.get_token();
        }
        if (curr_token.name_ == Types::WhileEnd) {
            break;
        }
        auto expr = ParseAll();
        if (expr != nullptr) {
            args.push_back(std::move(expr));
        }
        curr_token = lex_.get_token();
    }
    lex_.NextToken();
    return std::make_unique<WhileAst>(std::move(cond), std::move(args));
}

std::unique_ptr<AstNode> Parser::ParseFor() {
    auto name_of_variable = lex_.get_token().value_;
    lex_.NextToken();
    auto curr_token = lex_.get_token();
    auto cond = ParseExpression();
    std::vector<std::unique_ptr<AstNode>> args;
    while (curr_token.name_ != Types::ForEnd) {
        while (curr_token.name_ == Types::EndOfLine) {
            lex_.NextToken();
            curr_token = lex_.get_token();
        }
        if (curr_token.name_ == Types::ForEnd) {
            break;
        }
        auto expr = ParseAll();
        if (expr != nullptr) {
            args.push_back(std::move(expr));
        }
        curr_token = lex_.get_token();
    }
    lex_.NextToken();
    return std::make_unique<ForAst>(std::move(name_of_variable), std::move(cond), std::move(args));
}

bool Parser::IsEnd() const noexcept {
    return lex_.IsEnd();
}

std::unique_ptr<AstNode> Parser::ParseAll() {
    auto curr_token = lex_.get_token();
    if (!IsEnd()) {
        if (curr_token.name_ == Types::IfStart || curr_token.name_ == Types::ElseIfStart) {
            return ParseIf();
        } if (curr_token.name_ == Types::ElseStart) {
            lex_.NextToken();
            return ParseExpression();
        } else if (curr_token.name_ == Types::ForStart) {
            return ParseFor();
        } else if (curr_token.name_ == Types::WhileStart) {
            return ParseWhile();
        } else {
            return ParseExpression(); 
        }
    }
    return nullptr;
}

void Parser::set_roots() {
    root_.nodes_.push_back(std::move(ParseAll()));
    while (!IsEnd()) {
        root_.nodes_.push_back(std::move(ParseAll()));
    }
}

Value Parser::eval(std::ostream& os) {
    while (!IsEnd()) {            
        while (!IsEnd() && lex_.get_token().name_ != Types::EndOfLine) {
            auto el = ParseAll();
            if (el != nullptr) {
                root_.nodes_.push_back(std::move(el));
            }
        }

        if (lex_.get_token().name_ == Types::EndOfLine) {
            lex_.NextToken();
        }
    }
    return root_.eval(values, os).first;
}    
