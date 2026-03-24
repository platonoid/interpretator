#pragma once
#include <iostream>
#include <vector>
#include <variant>
#include <string>
#include <memory>
#include <unordered_map>
#include <typeinfo>
#include <random>
#include <algorithm>
#include <functional>
#include <sstream>

bool IsNum(const std::string& val);

bool IsFuncWord(const std::string& str);

bool IsOperatorWord(const std::string& str);

bool IsSignalWord(const std::string& str);

bool IsOper(char el);

bool IsString(const std::string& val);

bool IsVariable(const std::string& val);

enum class Types {
    Null,
    Num,
    String,
    Variable,
    FuncStart,
    FuncEnd,
    Values,
    Oper,
    Equal,
    Plus,
    Minus,
    Assign,
    Multiply,
    Divide,
    NotEqual,
    Less,
    Bigger,
    Degree,
    LessOrEqual,
    BiggerOrEqual,
    Mod,
    And, 
    Or,
    Not,
    LeftBoarder,
    RightBoarder,
    ArrayStart,
    ArrayEnd,
    Index,
    Array,
    IfStart,
    IfEnd,
    If,
    ElseStart,
    ElseIfStart,
    WhileStart,
    WhileEnd,
    While,
    ForStart,
    ForEnd,
    For,
    Continue,
    Break,
    FuncWord,
    EndOfLine,
    Comma,
    Return,
    PlusAssign,
    MinusAssign,
    MultiplyAssign,
    DivideAssign,
    ModAssign,
    DegreeAssign,
    Then
};

struct Token {
    Types name_;
    std::string value_ = "";

    Token(Types name, std::string&& value) : name_(name), value_(std::move(value)) {}
};

inline std::unordered_map<std::string, Types> oper_types {
    {"=", Types::Assign},
    {"==", Types::Equal},
    {"<", Types::Less},
    {">", Types::Bigger},
    {"<=", Types::LessOrEqual},
    {">=", Types::BiggerOrEqual},
    {"+", Types::Plus},
    {"-", Types::Minus},
    {"*", Types::Multiply},
    {"/", Types::Divide},
    {"%", Types::Mod},
    {"and", Types::And},
    {"or", Types::Or},
    {"not", Types::Not},
    {"!=", Types::NotEqual},
    {"^", Types::Degree},
    {"!", Types::Not},
    {"+=", Types::PlusAssign},
    {"-=", Types::MinusAssign},
    {"*=", Types::MultiplyAssign},
    {"/=", Types::DivideAssign},
    {"%=", Types::ModAssign},
    {"^=", Types::DegreeAssign}
};

inline std::unordered_map<std::string, Types> words_and_symbols {
    {"while", Types::WhileStart},
    {"if", Types::IfStart},
    {"elseif", Types::ElseIfStart},
    {"else", Types::ElseStart},
    {"nil", Types::Null},
    {"function", Types::FuncStart},
    {"(", Types::LeftBoarder},
    {")", Types::RightBoarder},
    {",", Types::Comma},
    {"continue", Types::Continue},
    {"break", Types::Break},
    {"return", Types::Return},
    {"\n", Types::EndOfLine},
    {"then", Types::Then}
};


class Lexer {
    std::string value_ = " ";
    std::vector<std::string> objects_;
    std::vector<Token> tokens_;
    size_t index_ = 0;

    std::unordered_map<std::string, int> priorities {
        {"+", 100},
        {"-", 100},
        {"*", 200},
        {"/", 200},
        {"=", 0}
    };
public:
    Lexer(const std::string&& value);

    void split_value();

    void set_tokens();

    bool IsEnd() const noexcept;

    void NextToken() noexcept;

    Token get_token() const noexcept;

    int get_priority(const std::string& operation);
};