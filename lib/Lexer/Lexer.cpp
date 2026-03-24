#include "Lexer.hpp"

bool IsNum(const std::string& val) {
    if (val == "true" || val == "false") {
        return true;
    } else if (val.find('.') != std::string::npos) {
        if (std::count(val.begin(), val.end(), '.') == 1) {
            return true;
        } else {
            return false;
        }
    } else if (val.find('e') != std::string::npos) {
        if (std::count(val.begin(), val.end(), 'e') == 1) {
            return std::isdigit(val[0]);
        } else {
            return false;
        }
    }
   return std::isdigit(val[0]);
}

bool IsFuncWord(const std::string& str) {
    std::vector<std::string> words = {"print", "abs", "println", "read",
         "stacktrace", "ceil", "floor", "round", "sqrt",
          "rnd", "parse_num", "to_string", "len", "lower",
            "upper", "split", "join", "replace", "range", "push", "pop",
             "insert", "remove", "sort", "stacktrace", "read"};

    for (auto& r : words) {
        if (r.size() == str.size() && r == str) {
            return true;
        }
    } 
    return false;
}

bool IsOperatorWord(const std::string& str) {
    std::vector<std::string> words = {"not", "or", "and"};

    for (auto& r : words) {
        if (r.size() == str.size() && r == str) {
            return true;
        }
    } 
    return false;
}

bool IsSignalWord(const std::string& str) {
    std::vector<std::string> words = {"return", "break", "continue"};

    for (auto& r : words) {
        if (r.size() == str.size() && r == str) {
            return true;
        }
    } 
    return false;
}

bool IsStatementWord(const std::string& str) {
    std::vector<std::string> words = {"while", "if", "for"};

    for (auto& r : words) {
        if (r.size() == str.size() && r == str) {
            return true;
        }
    } 
    return false;
}

bool IsOper(char el) {
    std::string opers = "+-*^%<>/%=!";
    return opers.find(el) != std::string::npos;
}

bool IsString(const std::string& val) {
    return val.back() == '\"' && val.back() == '\"';
}

bool IsVariable(const std::string& val) {
    if (IsFuncWord(val)) {
        return false;
    }
    for (char el : val) {
        if (!std::isalnum(el) && el != '_') {
            return false;
        }
    }
    return true;
}

Lexer::Lexer(const std::string&& value) : value_(std::move(value)) {
    split_value();
    set_tokens();
}

void Lexer::split_value() {
    std::string token;
    for (size_t i = 0; i < value_.size(); i++) {
        if (token == "if") {
            objects_.push_back(token);
            token.clear();
        } else if (token == "for") {
            while (token.find("in") == std::string::npos && objects_[objects_.size() - 1] != "end") {
                if (value_[i] == ' ') {
                    i++;
                    continue;
                }
                token += value_[i];
                i++;
            }
            objects_.push_back(token);
            token.clear();
        } else if (IsOperatorWord(token) || IsStatementWord(token)) {
            objects_.push_back(token);
            token.clear();
        } else if (token == "end") {
            objects_.push_back(token);
            token.clear();
        } else if (token == "function") {
            objects_.push_back(token);
            token.clear();
            token += value_[i];
        } else if (value_[i] == ' ' || value_[i] == '\t' || value_[i] == '\r') {
            if (!token.empty()) {
                objects_.push_back(token);
                token.clear();
            }
        } else if (token == " " || token == "\t" || token == "\r") {
            token.clear();
            token += value_[i];
        } else if (token == "\"") {
            token += value_[i];
            i++;
            while (value_[i] != '\"') {
                if (value_[i] == '"') throw std::runtime_error{"bad string"};
                token += value_[i];
                i++;
            }
            token += value_[i];
            objects_.push_back(token);
            token.clear();
        } else if (IsFuncWord(token) && (value_[i + 1] == '(' || value_[i + 1] == ')')) {
            if (!token.empty()) {
                objects_.push_back(token);
                token.clear();
            }
            token += value_[i];
        } else if (value_[i] == '/' && value_[i + 1] == '/') {
            if (!token.empty()) {
                objects_.push_back(token);
                token.clear();
            }
            while (value_[i] != '\n') {
                i++;
            }
        } else if (IsOper(value_[i])) {
            if (i > 0 && (IsOper(value_[i - 1]) && value_[i] == '=')) {
                token += value_[i];
                objects_.push_back(token);
                token.clear();
            } else if (i > 1 && value_[i - 1] == 'e' && std::isdigit(value_[i - 2])) {
                token += value_[i];
            } else {
                if (!token.empty()) {
                    objects_.push_back(token);
                    token.clear();
                }
                token += value_[i];
            }
        } else if ((value_[i] == '(' || value_[i] == ':' || value_[i] == '\n' || value_[i] == ')')) {
            if (!token.empty()) {
                objects_.push_back(token);
                token.clear();
            } 
            token += value_[i];
            objects_.push_back(token);
            token.clear();
        } else if (token == "(" || token == ":" || token == "\n" || token == ")") {
            objects_.push_back(token);
            token.clear(); 
            token += value_[i];
        } else if (value_[i] == '[') {
            if (!token.empty()) {
                objects_.push_back(token);
                token.clear();
            }
            token += value_[i];
            objects_.push_back(token);
            token.clear();
        } else if (value_[i] == ',') {
            if (!token.empty()) {
                objects_.push_back(token);
                token.clear();
            }
            token += value_[i];
            objects_.push_back(token);
            token.clear();
        } else if (token == ",") {
            if (!token.empty()) {
                objects_.push_back(token);
                token.clear();
            }
            token += value_[i];
            objects_.push_back(token);
            token.clear();
        } else if (value_[i] == ']') {
            if (!token.empty()) {
                objects_.push_back(token);
                token.clear();
            } 
            token += value_[i];
            objects_.push_back(token);
            token.clear();
        } else if (token == "read" && value_[i + 1] == '(' && value_[i + 2] == ')') {
            std::string str = "";
            std::getline(std::cin, str);
            value_.replace(value_.find("read()"), 6, str);
        } else {
            if (IsOper(token[0])) {
                objects_.push_back(token);
                token.clear();
            }
            token += value_[i];
        } 
    }
    if (!token.empty()) {
        objects_.push_back(token);
    }
}

void Lexer::set_tokens() {
    for (size_t i = 0; i < objects_.size(); i++) {
        if (IsNum(objects_[i])) {
            tokens_.emplace_back(Types::Num, std::move(objects_[i]));
        } else if (IsString(objects_[i])) {
            tokens_.emplace_back(Types::String, std::move(objects_[i]));
        } else if (objects_[i] == "end" && objects_[i + 1] == "if") {
            tokens_.emplace_back(Types::IfEnd, std::move(objects_[i]));
            i++;
        } else if (objects_[i] == "end" && objects_[i + 1] == "for") {
            tokens_.emplace_back(Types::ForEnd, std::move(objects_[i]));
            i++;
        } else if (objects_[i].find("for") != std::string::npos) {
            size_t for_index = objects_[i].find("for");
            size_t in_index = objects_[i].find("in");
            tokens_.emplace_back(Types::ForStart, std::move(objects_[i].substr(for_index + 3, in_index - 3 - for_index)));
        } else if (objects_[i] == "end" && objects_[i + 1] == "function") {
            tokens_.emplace_back(Types::FuncEnd, std::move(objects_[i] + " " + objects_[i + 1]));
            i++;
        } else if (objects_[i] == "end" && objects_[i + 1] == "while") {
            tokens_.emplace_back(Types::WhileEnd, std::move(objects_[i]));
            i++;
        } else if (words_and_symbols.find(objects_[i]) != words_and_symbols.end()) {
            tokens_.emplace_back(words_and_symbols[objects_[i]], std::move(objects_[i]));
        } else if (IsOperatorWord(objects_[i])) {
            tokens_.emplace_back(Types::Oper, std::move(objects_[i]));
        } else if (IsFuncWord(objects_[i])) {
            tokens_.emplace_back(Types::FuncWord, std::move(objects_[i]));
        } else if (objects_[i] == "[") {
            if ((i > 0) && (tokens_[tokens_.size() - 1].name_ == Types::String 
                || tokens_[tokens_.size() - 1].name_ == Types::ArrayEnd 
                    || tokens_[tokens_.size() - 1].name_ == Types::Index 
                        || tokens_[tokens_.size() - 1].name_ == Types::Variable)) {
                i++;
                std::string val = "";
                while(objects_[i] != "]") {
                    val += objects_[i];
                    i++;
                }
                tokens_.emplace_back(Types::Index, std::move(val));
            } else {
                tokens_.emplace_back(Types::ArrayStart, std::move(objects_[i]));
            }
        } else if (objects_[i] == "]") {
            tokens_.emplace_back(Types::ArrayEnd, std::move(objects_[i]));
        } else if (IsVariable(objects_[i])) {
            tokens_.emplace_back(Types::Variable, std::move(objects_[i]));
        } else {
            if (oper_types.find(objects_[i]) == oper_types.end()) {
                throw std::runtime_error{"bad oper " + objects_[i]};
            }
            tokens_.emplace_back(oper_types[objects_[i]], std::move(objects_[i]));
        }
    }
}

bool Lexer::IsEnd() const noexcept {
    if (index_ >= tokens_.size() - 1) {
        return true;
    }
    return false;
}

void Lexer::NextToken() noexcept {
    index_++;
}

Token Lexer::get_token() const noexcept {
    return tokens_[index_];
}

int Lexer::get_priority(const std::string& operation) {
    if (priorities.find(operation) != priorities.end()) {
        return priorities[operation];
    }
    return 0;
}