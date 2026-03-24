#include "AST.hpp"

Result RootAstNode::eval(Stack& values, std::ostream& os) {
    Value result;
    for (auto& el : nodes_) {
        result = el->eval(values, os).first;
    }
    return {result, Signals::None};
};

Result ExprAST::eval(Stack& values, std::ostream& os) {
    throw std::runtime_error{"Something went wrong"};
};

Result StatementAST::eval(Stack& values, std::ostream& os) {
    throw std::runtime_error{"Something went wrong"};
};

Result ExprStatementAst::eval(Stack& values, std::ostream& os) {
    throw std::runtime_error{"Something went wrong"};
};

Result AstNode::eval(Stack& values, std::ostream& os) {
    throw std::runtime_error{"Something went wrong"};
};

Result NullAst::eval(Stack& values, std::ostream& os) {
    return {std::make_shared<NullAst>(), Signals::None};
}

std::unique_ptr<ExprAST> NullAst::copy(Stack& values) {
    return std::make_unique<NullAst>();
};

std::unique_ptr<ExprAST> ExprStatementAst::copy(Stack& values) {
    return std::make_unique<NullAst>();
};

NumAst::NumAst(std::string&& value) {
    if (value == "true") {
        value_ = 1;
    } else if (value == "false") {
        value_ = 0;
    } else {
        try {
            value_ = std::stod(value);
        } catch(...) {
            throw std::runtime_error("bad value");
        }
    }
}

Result NumAst::eval(Stack& values, std::ostream& os) {
    return {value_, Signals::None};
}

std::unique_ptr<ExprAST> NumAst::copy(Stack& values) {
    return std::make_unique<NumAst>(value_);
};

bool isEscSeqstring(const std::string& str) {
    if (str.length() <= 1) return false;
    return (str.front() == '"' && str.back() == '"' &&
            (str[0] != '\\' || str[1] != '"') && (str[str.size() - 2] != '\\' || str.back() != '"'));
}

StringAst::StringAst(std::string&& value) {
     if (isEscSeqstring(value)) {
        value_ = value.substr(1, value.size() - 2);
    } else {
        value_ = value;
    }
}

Result StringAst::eval(Stack& values, std::ostream& os) {
    std::string copy = value_;
    return {std::make_unique<StringAst>(std::move(value_)), Signals::None};
}

std::unique_ptr<ExprAST> StringAst::copy(Stack& values) {
    std::string copy = value_;
    return std::make_unique<StringAst>(std::move(copy));
};

Result VariableAst::eval(Stack& values, std::ostream& os) {
    auto index = values.back().find(key_);
    for (auto it = values.rbegin(); it != values.rend(); ++it) {
        auto found = it->find(key_);
        if (found != it->end()) {
            return {found->second, Signals::None};
        }
    }

    values.back()[key_] = std::make_shared<NullAst>();
    return {values.back()[key_], Signals::None};
}

std::unique_ptr<ExprAST> VariableAst::copy(Stack& values) {
    auto index = values.back().find(key_);
    if (index != values.back().end()) {
        if (std::holds_alternative<double>(values.back()[key_])) {
            return std::make_unique<NumAst>(std::get<double>(values.back()[key_]));
        } else if (std::holds_alternative<StringPtr>(values.back()[key_])) {
            return std::get<StringPtr>(values.back()[key_])->copy(values);
        }
    }
    return std::make_unique<NullAst>();
};

std::unique_ptr<ExprAST> ArrayAst::copy(Stack& values) {
    std::vector<std::shared_ptr<ExprAST>> list;
    for (auto& el : list_) {
        list.push_back(std::move(el->copy(values)));
    }
    return std::make_unique<ArrayAst>(std::move(list));
};

std::string MakeString(Value val, Stack& values, std::ostream& os) {
    if (std::holds_alternative<double>(val)) {
        double num = std::get<double>(val);
        if (floor(num) == num) {
            return std::to_string((long long)(num));
        }
        return std::to_string(num);
    } else if (std::holds_alternative<StringPtr>(val)) {
        return std::get<StringPtr>(val)->value_;
    } else if (std::holds_alternative<ArrayAst*>(val)) {
        auto res = std::get<ArrayAst*>(val);
        std::string str = "[";
        for (size_t i = 0; i < res->list_.size(); i++) {
            if (i != 0) {
                str += ", ";
            }
            str += MakeString(res->list_[i]->eval(values, os).first, values, os);
        }
        str += ']';
        return str;
    } else if (std::holds_alternative<std::shared_ptr<NullAst>>(val)) {
        return "nil";
    }
    throw std::runtime_error{"bad MakeString"};
}

Result ModDouble(double& num1, double& num2) {
    if (floor(num1) != num1 || floor(num2) != num2) throw std::runtime_error{"bad operation for float %"};
    return {(double)((long long)num1 % (long long)num2), Signals::None};
}

inline std::unordered_map<Types, std::function<Result(double&, double&)>> BinNumOps {
    {Types::Equal, [](double& num1, double& num2)
            {return Result{(double)(num1 == num2), Signals::None};}},
    {Types::NotEqual, [](double& num1, double& num2)
            {return Result{(double)(num1 != num2), Signals::None};}},

    {Types::Plus, [](double& num1, double& num2)
            {return Result{num1 + num2, Signals::None};}},

    {Types::Minus, [](double& num1, double& num2)
            {return Result{num1 - num2, Signals::None};}},

    {Types::Multiply, [](double& num1, double& num2)
            {return Result{num1 * num2, Signals::None};}},

    {Types::Mod, &ModDouble},
    {Types::Divide, [](double& num1, double& num2)
            {return Result{num1 / num2, Signals::None};}},

    {Types::Degree, [](double& num1, double& num2)
            {return Result{pow(num1, num2), Signals::None};}},

    {Types::Less, [](double& num1, double& num2)
            {return Result{(double)(num1 < num2), Signals::None};}},

    {Types::LessOrEqual, [](double& num1, double& num2) 
            {return Result{(double)(num1 <= num2), Signals::None};}},

    {Types::Bigger,[](double& num1, double& num2)
            {return Result{(double)(num1 > num2), Signals::None};}},

    {Types::BiggerOrEqual, [](double& num1, double& num2) 
            {return Result{(double)(num1 >= num2), Signals::None};}},

    {Types::And, [](double& num1, double& num2) 
            {return Result{(double)(num1 && num2), Signals::None};}},
            
    {Types::Or, [](double& num1, double& num2) 
            {return Result{(double)(num1 || num2), Signals::None};}}
};

inline std::unordered_map<Types, std::function<Result(VariableAst*, double&, Stack&, std::ostream&)>> NumsAssign {
    {Types::PlusAssign, [](VariableAst* var, double& num, Stack& values, std::ostream& os) {
        if (!std::holds_alternative<double>(values.back()[var->key_])) throw std::runtime_error{"bad operands"};
        values.back()[var->key_] = std::get<double>(values.back()[var->key_]) + num;
        return Result{values.back()[var->key_], Signals::None};}},
    
    {Types::MinusAssign, [](VariableAst* var, double& num, Stack& values, std::ostream& os) {
        if (!std::holds_alternative<double>(values.back()[var->key_])) throw std::runtime_error{"bad operands"};
        values.back()[var->key_] = std::get<double>(values.back()[var->key_]) - num;
        return Result{values.back()[var->key_], Signals::None};}},

    {Types::MultiplyAssign, [](VariableAst* var, double& num, Stack& values, std::ostream& os) {
        if (!std::holds_alternative<double>(values.back()[var->key_])) throw std::runtime_error{"bad operands"};
        values.back()[var->key_] = std::get<double>(values.back()[var->key_]) * num;
        return Result{values.back()[var->key_], Signals::None};}},

    {Types::DivideAssign, [](VariableAst* var, double& num, Stack& values, std::ostream& os) {
        if (!std::holds_alternative<double>(values.back()[var->key_])) throw std::runtime_error{"bad operands"};
        values.back()[var->key_] = std::get<double>(values.back()[var->key_]) / num;
        return Result{values.back()[var->key_], Signals::None};}},

    {Types::ModAssign, [](VariableAst* var, double& num, Stack& values, std::ostream& os) {
        if (!std::holds_alternative<double>(values.back()[var->key_])) throw std::runtime_error{"bad operands"};
        values.back()[var->key_] = (double)((long long)std::get<double>(values.back()[var->key_]) % (long long)num);
        return Result{values.back()[var->key_], Signals::None};}},
    
    {Types::DegreeAssign, [](VariableAst* var, double& num, Stack& values, std::ostream& os) {
        if (!std::holds_alternative<double>(values.back()[var->key_])) throw std::runtime_error{"bad operands"};
        values.back()[var->key_] = (pow(std::get<double>(values.back()[var->key_]), num));
        return Result{values.back()[var->key_], Signals::None};}},
};

Result MinusString(std::string& str1, std::string& str2) {
    size_t index = str1.size();
    if (str1.rfind(str2) != std::string::npos) {
        index = str1.rfind(str2);
    }
    return {std::make_shared<StringAst>(str1.substr(0, index)), Signals::None};
}

inline std::unordered_map<Types, std::function<Result(std::string&, std::string&)>> BinStrOps {
    {Types::Equal, [](std::string& num1, std::string& num2)
            {return Result{(double)(num1 == num2), Signals::None};}},
    {Types::NotEqual, [](std::string& num1, std::string& num2)
            {return Result{(double)(num1 != num2), Signals::None};}},
    {Types::Plus, [](std::string& num1, std::string& num2)
            {return Result{std::make_shared<StringAst>(num1 + num2), Signals::None};}},
    {Types::Minus, &MinusString},
    {Types::Less, [](std::string& num1, std::string& num2)
            {return Result{(double)(num1 < num2), Signals::None};}},
    {Types::LessOrEqual, [](std::string& num1, std::string& num2)
            {return Result{(double)(num1 <= num2), Signals::None};}},
    {Types::Bigger,[](std::string& num1, std::string& num2)
            {return Result{(double)(num1 > num2), Signals::None};}},
    {Types::BiggerOrEqual, [](std::string& num1, std::string& num2)
            {return Result{(double)(num1 >= num2), Signals::None};}}
};

Result StrPlusNum(std::string& str, double& num) {
    std::string result = "";
    if (floor(num) == num) {
        result = str + std::to_string((long long)num);
    } else {
        result = str + std::to_string(num);
    }
    return {std::make_shared<StringAst>(std::move(result)), Signals::None};
}

Result StrMultiply(std::string& str, double& num) {
    std::string new_line = "";
    for (double i = 0; i < num; i++) {
        new_line += str;
    }
    return {std::make_shared<StringAst>(std::move(new_line)), Signals::None};
}

Result ArrayEqual(ArrayAst* arr1, ArrayAst* arr2, Stack& values, std::ostream& os) {
    if (arr1->list_.size() != arr2->list_.size()) {return {0.0, Signals::None};}
    for (size_t i = 0; i < arr1->list_.size(); i++) {
        if (arr1->list_[i]->eval(values, os) != arr2->list_[i]->eval(values, os)) {
            return {0.0, Signals::None};
        }
    }
    return {1.0, Signals::None};
}

Result ArrayNotEqual(ArrayAst* arr1, ArrayAst* arr2, Stack& values, std::ostream& os) {
    if (arr1->list_.size() != arr2->list_.size()) {return {1.0, Signals::None};}
    size_t count = 0;
    for (size_t i = 0; i < arr1->list_.size(); i++) {
        if (arr1->list_[i]->eval(values, os) == arr2->list_[i]->eval(values, os)) {
            count++;
        }
    }
    return {(double)(count != arr1->list_.size()), Signals::None};
}

Result ArrayPlus(ArrayAst* arr1, ArrayAst* arr2, Stack& values, std::ostream& os) {
    auto new_arr = std::make_unique<ArrayAst>();
    for (auto& el : arr1->list_) {
        new_arr->list_.push_back(el->copy(values));
    }
    size_t size = arr2->list_.size();
    for (size_t i = 0; i < size; i++) {
        if (arr2->list_[i]) {
            new_arr->list_.push_back(arr2->list_[i]->copy(values));
        }
    }
    return {new_arr.release(), Signals::None};
}

inline std::unordered_map<Types, std::function<Result(ArrayAst*, ArrayAst*, Stack& values, std::ostream& os)>> BinArrOps {
    {Types::Equal, &ArrayEqual},
    {Types::NotEqual, &ArrayNotEqual},
    {Types::Plus, &ArrayPlus},
};

inline std::unordered_map<Types, std::function<Result(std::string&, double&)>> BinStrNumOps {
    {Types::Plus, &StrPlusNum},
    {Types::Multiply, &StrMultiply}
};

Result BinaryOPAst::eval(Stack& values, std::ostream& os) {
    auto first_result = first_value_->eval(values, os);
    auto second_result = second_value_->eval(values, os);
    if (oper_ == Types::Assign) {
        VariableAst* var = dynamic_cast<VariableAst*>(first_value_.get());
        if (!var) throw std::runtime_error{"bad variable_"};
        values.back()[var->key_] = second_result.first;
        return {values.back()[var->key_], Signals::None};
    }

    if (std::holds_alternative<std::shared_ptr<NullAst>>(first_result.first) 
            || std::holds_alternative<std::shared_ptr<NullAst>>(second_result.first)) {
        switch(oper_) {
            case(Types::Equal) : {
                return {(double)(std::holds_alternative<std::shared_ptr<NullAst>>(first_result.first)
                        && std::holds_alternative<std::shared_ptr<NullAst>>(second_result.first)), Signals::None};
            }
            case(Types::NotEqual) : {
                return {(double)(std::holds_alternative<std::shared_ptr<NullAst>>(first_result.first)
                        != std::holds_alternative<std::shared_ptr<NullAst>>(second_result.first)), Signals::None};
            }
            default : {}
        }
    }

    if (std::holds_alternative<double>(first_result.first)
        && std::holds_alternative<double>(second_result.first)) {
        double res1 = std::get<double>(first_result.first);
        double res2 = std::get<double>(second_result.first);
        if (BinNumOps.find(oper_) != BinNumOps.end()) {
            return BinNumOps[oper_](res1, res2);
        }

        VariableAst* var = dynamic_cast<VariableAst*>(first_value_.get());
        if (var) {
            if (NumsAssign.find(oper_) != NumsAssign.end()) {
                return NumsAssign[oper_](var, res2, values, os);
            }
        }
    } 

    if (std::holds_alternative<StringPtr>(first_result.first)
        && std::holds_alternative<StringPtr>(second_result.first)) {
        std::string res1 = std::get<StringPtr>(first_result.first)->value_;
        std::string res2 = std::get<StringPtr>(second_result.first)->value_;
        if (BinStrOps.find(oper_) != BinStrOps.end()) {
            return BinStrOps[oper_](res1, res2);
        }
    } 

    if (std::holds_alternative<ArrayAst*>(first_result.first)
        && std::holds_alternative<ArrayAst*>(second_result.first)) {
        ArrayAst* res1 = std::get<ArrayAst*>(first_result.first);
        ArrayAst* res2 = std::get<ArrayAst*>(second_result.first);
        if (BinArrOps.find(oper_) != BinArrOps.end()) {
            return BinArrOps[oper_](res1, res2, values, os);
        }
    }

    if (std::holds_alternative<StringPtr>(first_result.first)
        && std::holds_alternative<double>(second_result.first)) {
        std::string res1 = std::get<StringPtr>(first_result.first)->value_;
        double res2 = std::get<double>(second_result.first);
        if (BinStrNumOps.find(oper_) != BinStrNumOps.end()) {
            return BinStrNumOps[oper_](res1, res2);
        }
    }

    if (std::holds_alternative<ArrayAst*>(first_result.first)
        && std::holds_alternative<double>(second_result.first)) {
        if (oper_ == Types::Multiply) {
            ArrayAst* res1 = std::get<ArrayAst*>(first_result.first);
            auto new_arr = std::make_unique<ArrayAst>();
            for (auto& el : res1->list_) {
                new_arr->list_.push_back(el->copy(values));
            }
            size_t size = res1->list_.size();
            double count = std::get<double>(second_result.first);
            for (double i = 1; i < count; i++) {
                for (size_t j = 0; j < size; j++) {
                    new_arr->list_.push_back(res1->list_[j]->copy(values));
                }
            }
            return {new_arr.release(), Signals::None};
        }
    }

    throw std::runtime_error{"bad operation"};
}

std::unique_ptr<ExprAST> BinaryOPAst::copy(Stack& values) {
    std::unique_ptr<ExprAST> first_value = first_value_->copy(values);
    std::unique_ptr<ExprAST> second_value = second_value_->copy(values);
    Types oper = oper_;
    return std::make_unique<BinaryOPAst>(std::move(oper), std::move(first_value), std::move(second_value));
};

inline std::unordered_map<Types, std::function<Result(double&)>> UnaryNumOps {
    {Types::Minus, [](double& num) {return Result{-num, Signals::None};}},
    {Types::Plus, [](double& num) {return Result{+num, Signals::None};}},
    {Types::Not, [](double& num) {return Result{(double)(!num), Signals::None};}}
};

Result LeftUnaryOpAst::eval(Stack& values, std::ostream& os) {
    auto result = value_->eval(values, os);
    if (std::holds_alternative<double>(result.first)) {
        double num = std::get<double>(result.first);
        if (UnaryNumOps.find(oper_) != UnaryNumOps.end()) {
            return UnaryNumOps[oper_](num);
        }
    } 
    throw std::runtime_error{"bad operation"};
}

std::unique_ptr<ExprAST> LeftUnaryOpAst::copy(Stack& values) {
    std::unique_ptr<ExprAST> value = value_->copy(values);
    Types oper = oper_;
    return std::make_unique<LeftUnaryOpAst>(oper, std::move(value));
};

Result IndexOpAst::eval(Stack& values, std::ostream& os) {
    auto result = value_->eval(values, os).first;
    if (std::holds_alternative<StringPtr>(result)) {
        std::string copy = std::get<StringPtr>(result)->value_;
        if (oper_.find(":") != std::string::npos) {
            auto index = oper_.find(":");
            size_t num1 = 0;
            size_t num2 = 0;
            if (index != 0) {
                num1 = std::stoll(oper_.substr(0, index));
            }
            if (index != oper_.size() - 1) {
                num2 = std::stoll(oper_.substr(index + 1, oper_.size() - index - 1));
            }
            std::string answer = "";
            if (num1 < 0) {
                num1 += copy.size();
            }
            if (num2 < 0) {
                num2 += copy.size();
            }
            if (num1 > copy.size() && num2 > copy.size()) throw std::runtime_error{"bad index"};
            if (num1 > num2) {
                throw std::runtime_error{"bad index"};
            }
            answer += copy.substr(num1, num2 - num1);
            if (oper_.size() == 1 && index) {
                return {std::make_shared<StringAst>(std::move(copy)), Signals::None};
            }
            return {std::make_shared<StringAst>(std::move(answer)), Signals::None};
        } else {
            std::string answer = "";
            answer += copy[std::stoll(oper_) >= 0 ? std::stoll(oper_) : std::stoll(oper_) + copy.size()];
            return {std::make_shared<StringAst>(std::move(answer)), Signals::None};
        }
    }
    if (std::holds_alternative<ArrayAst*>(result)) {
        ArrayAst* copy = std::get<ArrayAst*>(result);
        auto res = std::make_unique<ArrayAst>();
        if (oper_.find(":") != std::string::npos) {
            auto index = oper_.find(":");
            size_t num1 = 0;
            size_t num2 = 0;
            if (index != 0) {
                num1 = std::stoll(oper_.substr(0, index));
            }
            if (index != oper_.size() - 1) {
                num2 = std::stoll(oper_.substr(index + 1, oper_.size() - index - 1));
            } else {
                num2 = copy->list_.size();
            }
            if (num1 > copy->list_.size() || num2 > copy->list_.size()) throw std::runtime_error{"bad index"};
            if (num1 > num2) {
                throw std::runtime_error{"bad index"};
            }
            if (oper_.size() == 1 && index) {
                for (size_t i = 0; i < copy->list_.size(); i++) {
                    res->list_.push_back(copy->list_[i] ? copy->list_[i]->copy(values) : nullptr);
                }
            }
            for (size_t i = num1; i < num2; i++) {
                res->list_.push_back(copy->list_[i] ? copy->list_[i]->copy(values) : nullptr);
            }
            return {res.release(), Signals::None};
        } else {
            size_t index = 0;
            if (std::stoll(oper_) >= 0) {
                index = std::stoll(oper_);
            } else {
                index = std::stoll(oper_) + copy->list_.size();
            }
            return copy->list_[index]->eval(values, os);
        }
    }
    throw std::runtime_error{"bad operation"};
}

std::unique_ptr<ExprAST> IndexOpAst::copy(Stack& values) {
    std::unique_ptr<ExprAST> value = value_->copy(values);
    std::string oper = oper_;
    return std::make_unique<IndexOpAst>(std::move(oper), std::move(value));
};

void ChangeFuncMap(Stack& maps) {
    if (maps.size() < 2) return;
    auto last_map = std::move(maps.back());
    maps.pop_back();

    std::unordered_map<std::string, Value>& new_last_map = maps.back();
    for (const auto& [key_, value] : last_map) {
        if (new_last_map.find(key_) != new_last_map.end()) {
            if (std::holds_alternative<ArrayAst*>(value) 
                || std::holds_alternative<StringPtr>(value)) {
                new_last_map[key_] = value;  
            }
        }
    }
}

void ChangeMapLoop(Stack& maps) {
    if (maps.size() < 2) return;
    auto last_map = std::move(maps.back());
    maps.pop_back();

    std::unordered_map<std::string, Value>& new_last_map = maps.back();
    for (const auto& [key_, value] : last_map) {
        if (new_last_map.find(key_) != new_last_map.end()) {
            new_last_map[key_] = value;  
        }
    }
}

bool IsMore(Value str1, Value str2, Stack& values, std::ostream& os) {
    if (std::holds_alternative<double>(str1) 
        && std::holds_alternative<double>(str2)) {
        return std::get<double>(str1) < std::get<double>(str2);
    }

    if (std::holds_alternative<StringPtr>(str1)
        && std::holds_alternative<StringPtr>(str2)) {
        return std::get<StringPtr>(str1) < std::get<StringPtr>(str2);
    }

    if (std::holds_alternative<ArrayAst*>(str1) 
        && std::holds_alternative<ArrayAst*>(str2)) {
        return MakeString(str1, values, os) < MakeString(str2, values, os);
    }
    
    if (std::holds_alternative<double>(str1)) {
        return 0;
    }

    if (std::holds_alternative<StringPtr>(str1) 
        && (std::holds_alternative<ArrayAst*>(str2) || std::holds_alternative<FuncAst*>(str2))) {
        return 0;
    }

    if (std::holds_alternative<ArrayAst*>(str2) && std::holds_alternative<FuncAst*>(str2)) {
        return 1;
    }

    return 0;
}

Result BreakAst::eval(Stack& values, std::ostream& os) {
    return {std::make_unique<NullAst>(), Signals::Break};
}

std::unique_ptr<ExprAST> BreakAst::copy(Stack& values) {
    return std::make_unique<BreakAst>();
}

Result ContinueAst::eval(Stack& values, std::ostream& os) {
    return {std::make_unique<NullAst>(), Signals::Continue};
}

std::unique_ptr<ExprAST> ContinueAst::copy(Stack& values) {
    return std::make_unique<ContinueAst>();
}

Result ReturnAst::eval(Stack& values, std::ostream& os) {
    return {value_->eval(values, os).first, Signals::Return};
}

std::unique_ptr<ExprAST> ReturnAst::copy(Stack& values) {
    return std::make_unique<ReturnAst>(std::move(value_->copy(values)));
}

Result stacktrace(Stack& values, std::ostream& os) {
    for (auto& [key, val] : values.back()) {
        os << key << " = " << MakeString(val, values, os) << '\n';
    }
    return {std::make_shared<StringAst>(), Signals::None};
}

inline std::unordered_map<std::string, std::function<Result(Stack&, std::ostream&)>> FuncWithZeroArgs {
    {"stacktrace", &stacktrace}
};

Result Print(Value value, Stack& values, std::ostream& os) {
    os << MakeString(value, values, os);
    return {std::make_shared<StringAst>(), Signals::None};
}

Result PrintLn(Value value, Stack& values, std::ostream& os) {
    os << MakeString(value, values, os) << '\n';
    return {std::make_shared<StringAst>(), Signals::None};
}

inline std::unordered_map<std::string, std::function<Result(Value, Stack&, std::ostream&)>> FuncWithOneArg {
    {"print", &Print},
    {"println", &PrintLn}
};

inline std::unordered_map<std::string, std::function<Result(double, Stack&, std::ostream&)>> NumFuncs {
    {"abs", [](double value, Stack& values, std::ostream& os)
        {return Result{std::abs(value), Signals::None};}},
    {"ceil", [](double value, Stack& values, std::ostream& os)
        {return Result{std::ceil(value), Signals::None};}},
    {"floor", [](double value, Stack& values, std::ostream& os)
        {return Result{std::floor(value), Signals::None};}},
    {"round", [](double value, Stack& values, std::ostream& os)
        {return Result{std::round(value), Signals::None};}},
    {"sqrt", [](double value, Stack& values, std::ostream& os)
        {return Result{std::sqrt(value), Signals::None};}},
    {"rnd", [](double value, Stack& values, std::ostream& os)
        {return Result{(double)(std::rand() % (long long)(value)), Signals::None};}},
    {"to_string", [](double value, Stack& values, std::ostream& os) 
        { return Result{std::make_shared<StringAst>(std::move(MakeString(value, values, os))), Signals::None};}}
};

Result ParseNum(StringPtr value, Stack& values, std::ostream& os) {
    std::string str = value->value_;
    std::string result = "";
    for (char el : str) {
        if (std::isdigit(el)) {
            result += el;
        } else {
            return {std::make_shared<NullAst>(), Signals::None};
        }
    }
    return {std::stod(result), Signals::None};
}

Result Lower(StringPtr value, Stack& values, std::ostream& os) {
    std::string lower_str = value->value_;
    std::transform(lower_str.begin(), lower_str.end(), lower_str.begin(),
            [](unsigned char c){ return std::tolower(c);});
    return {std::make_shared<StringAst>(std::move(lower_str)), Signals::None};
}

Result Upper(StringPtr value, Stack& values, std::ostream& os) {
    std::string upper_str = value->value_;
    std::transform(upper_str.begin(), upper_str.end(), upper_str.begin(),
            [](unsigned char c){ return std::toupper(c);});
    return {std::make_shared<StringAst>(std::move(upper_str)), Signals::None};
}

Result StrLen(StringPtr value, Stack& values, std::ostream& os) {
    return {(double)(value->value_.size()), Signals::None};
}

inline std::unordered_map<std::string, std::function<Result(StringPtr, Stack&, std::ostream&)>> StringFuncsOneArg {
    {"parse_num", &ParseNum},
    {"lower", &Lower},
    {"upper", &Upper},
    {"len", &StrLen}
};

Result range(double x, double y, double step, Stack& values, std::ostream& os) {
    auto arr = std::make_unique<ArrayAst>();
    double i = x;
    while (x > y ? i >= y + 1 : i <= y - 1) {
        arr->list_.push_back(std::make_unique<NumAst>(i));
        i += step;
    }
    return {arr.release(), Signals::None};
}

inline std::unordered_map<std::string, std::function<Result(double, double, double, Stack&, std::ostream&)>> NumFuncsThreeArgs {
    {"range", &range}
};

Result split(StringPtr value1, StringPtr value2, Stack& values, std::ostream& os) {
    auto res = std::make_unique<ArrayAst>();
    std::string delimeter = value2->value_;
    std::string str = value1->value_;
    while (str.find(delimeter) != std::string::npos) {
        size_t index = str.find(delimeter);
        res->list_.push_back(std::make_unique<StringAst>(std::move(str.substr(0, index))));
        str = str.substr(index + delimeter.length(), str.length() - index - delimeter.length());
    }
    res->list_.push_back(std::make_unique<StringAst>(std::move(str)));
    return {res.release(), Signals::None};
}

inline std::unordered_map<std::string, std::function<Result(StringPtr, StringPtr, Stack&, std::ostream&)>> StringFuncsTwoArgs {
    {"split", &split}
};

Result replace(StringPtr str, StringPtr old_subst, StringPtr new_substr, Stack& values, std::ostream& os) {
    std::string value = str->value_;
    std::string old_substring = old_subst->value_;
    std::string new_substring = new_substr->value_;
    size_t pos = 0;
    while (value.find(old_substring, pos) != std::string::npos) {
        value.replace(pos, new_substring.size(), new_substring);
        pos += value.find(old_substring, pos); 
    }
    return {std::make_shared<StringAst>(std::move(value)), Signals::None};
}

inline std::unordered_map<std::string, std::function<Result(StringPtr, StringPtr, StringPtr, Stack&, std::ostream&)>> StringFuncsThreeArgs {
    {"replace", &replace}
};

Result Pop(ArrayAst* value, Stack& values, std::ostream& os) {
    value->list_.pop_back();
    return {value, Signals::None};
}

Result Len(ArrayAst* value, Stack& values, std::ostream& os) {
    return {(double)(value->list_.size()), Signals::None};
}

Result Sort(ArrayAst* value, Stack& values, std::ostream& os) {
    std::sort(value->list_.begin(), value->list_.end(),[&values, &os](std::shared_ptr<ExprAST>& a,
        std::shared_ptr<ExprAST>& b) {
        return IsMore(a->eval(values, os).first, b->eval(values, os).first, values, os);});
    return {value, Signals::None};
}

Result Remove(ArrayAst* arr, std::unique_ptr<ExprAST> element, Stack& values, std::ostream& os) {
    if (!std::holds_alternative<double>(element->eval(values, os).first)) {
        throw std::runtime_error{"bad index"};
    }
    arr->list_.erase(arr->list_.begin() + std::get<double>(element->eval(values, os).first));
    return {arr, Signals::None};
}

inline std::unordered_map<std::string, std::function<Result(ArrayAst*, Stack&, std::ostream&)>> ArraysFuncsOneArg {
    {"pop", &Pop},
    {"len", &Len},
    {"sort", &Sort}
};

Result join(ArrayAst* value1, std::unique_ptr<ExprAST> value2, Stack& values, std::ostream& os) {
    std::string res = "";
    if (!std::holds_alternative<StringPtr>(value2->eval(values, os).first)) {
        throw std::runtime_error{"bad delimeter"};
    }
    std::string delimeter = std::get<StringPtr>(value2->eval(values, os).first)->value_;            
    for (size_t i = 0; i < value1->list_.size() - 1; i++) {
        res += MakeString(value1->list_[i]->eval(values, os).first, values, os) + delimeter;
    }
    res += MakeString(value1->list_[value1->list_.size() - 1]->eval(values, os).first, values, os);
    return {std::make_shared<StringAst>(std::move(res)), Signals::None};
}

Result push(ArrayAst* value1, std::unique_ptr<ExprAST> value2, Stack& values, std::ostream& os) {
    value1->list_.push_back(std::move(value2));
    return {value1, Signals::None};
}

inline std::unordered_map<std::string, std::function<Result(ArrayAst*, std::unique_ptr<ExprAST>, Stack&, std::ostream&)>> ArraysFuncsTwoArgs {
    {"join", &join},
    {"push", &push},
    {"remove", &Remove}
};

Result insert(ArrayAst* arr, std::unique_ptr<ExprAST> index, std::unique_ptr<ExprAST> value, Stack& values, std::ostream& os) {
    if (!std::holds_alternative<double>(index->eval(values, os).first)) {
        throw std::runtime_error{"bad index"};
    }
    arr->list_.insert(arr->list_.begin() + std::get<double>(index->eval(values, os).first), value->copy(values));
    return {arr, Signals::None};
}

inline std::unordered_map<std::string, std::function<Result(ArrayAst*, std::unique_ptr<ExprAST>, std::unique_ptr<ExprAST>, Stack&, std::ostream&)>> ArraysFuncsThreeArgs {
    {"insert", &insert}
};

Result CallAst::eval(Stack& values, std::ostream& os) {
    if (pointer_to_func_ != nullptr &&
            std::holds_alternative<FuncAst*>(pointer_to_func_->eval(values, os).first)) {
        auto function = std::get<FuncAst*>(pointer_to_func_->eval(values, os).first);
        values.emplace_back();
        if (function->before_args.size() != args_.size()) throw std::runtime_error{"Argument Count Mismatch"};
        std::unordered_map<std::string, Value>& local_map = values.back();
        for (size_t i = 0; i < function->before_args.size(); i++) {
            local_map[function->before_args[i]] = args_[i]->eval(values, os).first;
        }
        Value res;
        for (auto& el : function->args_) {
            auto ans = el->eval(values, os);
            if (ans.second == Signals::Return) {
                ChangeFuncMap(values);
                return ans;
            } else if (ans.second == Signals::Break) {
                throw std::runtime_error{"bad place for break"};
            } else if (ans.second == Signals::Continue) {
                throw std::runtime_error{"bad place for continue"};
            }
            res = ans.first;
        }
        ChangeFuncMap(values);
        return {res, Signals::None};
    } else {
        if (args_.size() == 0 && FuncWithZeroArgs.find(func_) != FuncWithZeroArgs.end()) {
            return FuncWithZeroArgs[func_](values, os);
        }

        if (args_.size() == 1 && FuncWithOneArg.find(func_) != FuncWithOneArg.end()) {
            return FuncWithOneArg[func_](args_[0]->eval(values, os).first, values, os);
        }

        if (std::holds_alternative<double>(args_[0]->eval(values, os).first)) {
            if (args_.size() == 1 && NumFuncs.find(func_) != NumFuncs.end()) {
                return NumFuncs[func_](std::get<double>(args_[0]->eval(values, os).first), values, os);
            }
            if (args_.size() == 3 && NumFuncsThreeArgs.find(func_) != NumFuncsThreeArgs.end()) {
                if (!std::holds_alternative<double>(args_[0]->eval(values, os).first)
                    || !std::holds_alternative<double>(args_[1]->eval(values, os).first)
                     || !std::holds_alternative<double>(args_[2]->eval(values, os).first)) throw std::runtime_error{"Bad args for num func_"};
                double first_arg = std::get<double>(args_[0]->eval(values, os).first);
                double second_arg = std::get<double>(args_[1]->eval(values, os).first);
                double third_arg = std::get<double>(args_[2]->eval(values, os).first);
                return NumFuncsThreeArgs[func_](first_arg, second_arg, third_arg, values, os);
            }
        }

        if (std::holds_alternative<StringPtr>(args_[0]->eval(values, os).first)) {
            auto value = std::get<StringPtr>(args_[0]->eval(values, os).first);
            if (args_.size() == 1 && StringFuncsOneArg.find(func_) != StringFuncsOneArg.end()) {
                return StringFuncsOneArg[func_](value, values, os);
            }
            if (args_.size() == 2) {
                if (!std::holds_alternative<StringPtr>(args_[1]->eval(values, os).first)) throw std::runtime_error{"bad argument"};
                auto second_value = std::get<StringPtr>(args_[1]->eval(values, os).first);
                if (StringFuncsTwoArgs.find(func_) != StringFuncsTwoArgs.end()) {
                    return StringFuncsTwoArgs[func_](value, second_value, values, os);
                } 
            } 

            if (args_.size() == 3) {
                if (!std::holds_alternative<StringPtr>(args_[1]->eval(values, os).first)) throw std::runtime_error{"bad argument"};
                if (!std::holds_alternative<StringPtr>(args_[2]->eval(values, os).first)) throw std::runtime_error{"bad argument"};
                auto second_value = std::get<StringPtr>(args_[1]->eval(values, os).first);
                auto third_value = std::get<StringPtr>(args_[2]->eval(values, os).first);
                if (StringFuncsThreeArgs.find(func_) != StringFuncsThreeArgs.end()) {
                    return StringFuncsThreeArgs[func_](value, second_value, third_value, values, os);
                }
            } 
        }

        if (std::holds_alternative<ArrayAst*>(args_[0]->eval(values, os).first)) {
            auto value = std::get<ArrayAst*>(args_[0]->eval(values, os).first);
            if (args_.size() == 1 && ArraysFuncsOneArg.find(func_) != ArraysFuncsOneArg.end()) {
                return ArraysFuncsOneArg[func_](value, values, os);
            }
            if (args_.size() == 2 && ArraysFuncsTwoArgs.find(func_) != ArraysFuncsTwoArgs.end()) {
                return ArraysFuncsTwoArgs[func_](value, std::move(args_[1]), values, os);
            } 
            if (args_.size() == 3 && ArraysFuncsThreeArgs.find(func_) != ArraysFuncsThreeArgs.end()) {
                return ArraysFuncsThreeArgs[func_](value, std::move(args_[1]), std::move(args_[2]), values, os);
            }
        }
    }
    throw std::runtime_error{"bad value function"};
}

Result IfAst::eval(Stack& values, std::ostream& os) {
    if (std::holds_alternative<double>(cond_->eval(values, os).first)) {
        values.emplace_back();
        if (std::get<double>(cond_->eval(values, os).first) != 0) {
            for (auto& el : args_) {
                auto res = el->eval(values, os);
                if (res.second != Signals::None) {
                    ChangeMapLoop(values);
                    return {std::make_unique<NullAst>(), res.second};
                }
            }
        } else {
            size_t i = 0;
            while ((i < elseifs_.size()) && std::holds_alternative<double>(dynamic_cast<IfAst*>(elseifs_[i].get())->cond_->eval(values, os).first)) {
                if (std::get<double>(dynamic_cast<IfAst*>(elseifs_[i].get())->cond_->eval(values, os).first) != 0) {
                    for (auto& el : dynamic_cast<IfAst*>(elseifs_[i].get())->args_) {
                        auto res = el->eval(values, os);
                        if (res.second != Signals::None) {
                            return {std::make_unique<NullAst>(), res.second};
                        };
                    }
                    ChangeMapLoop(values);
                    return {std::make_shared<StringAst>(), Signals::None};
                } else {
                    i++;
                    continue;
                }
            }

            for (auto& el : else_) {
                auto res = el->eval(values, os);
                if (res.second != Signals::None) {
                    ChangeMapLoop(values);
                    return {std::make_unique<NullAst>(), res.second};
                };
            }
        }
        ChangeMapLoop(values);
    }
    return {std::make_shared<StringAst>(), Signals::None};
}

Result WhileAst::eval(Stack& values, std::ostream& os) {
    while (true) {
        values.emplace_back();
        if (std::holds_alternative<double>(cond_->eval(values, os).first)) {
            if (std::get<double>(cond_->eval(values, os).first) == 0) {
                ChangeMapLoop(values);
                return {std::make_shared<StringAst>(), Signals::None};
            }
        }
        for (auto& el : args_) {
            auto ans = el->eval(values, os);
            if (ans.second == Signals::Break) {
                ChangeMapLoop(values);
                return {std::make_shared<StringAst>(), Signals::None};
            } else if (ans.second == Signals::Continue) {
                break;
            } else if (ans.second == Signals::Return) {
                throw std::runtime_error{"bad place for return"};
            }
        }
    }
    ChangeMapLoop(values);
    return {std::make_shared<StringAst>(), Signals::None};
}

Result ForAst::eval(Stack& values, std::ostream& os) {
    if (std::holds_alternative<ArrayAst*>(array_->eval(values, os).first)) {
        values.emplace_back();
        auto arr = std::get<ArrayAst*>(array_->eval(values, os).first);
        values.back()[variable_] = arr->list_[0]->eval(values, os).first;
        for (size_t i = 0; i < arr->list_.size(); i++) {
            values.back()[variable_] = arr->list_[i]->eval(values, os).first;
            for (auto& el : args_) {
                auto ans = el->eval(values, os);
                if (ans.second == Signals::Break) {
                    ChangeMapLoop(values);
                    return {std::make_shared<StringAst>(), Signals::None};
                } else if (ans.second == Signals::Continue) {
                    break;
                } else if (ans.second == Signals::Return) {
                    throw std::runtime_error{"bad place for return"};
                }
            }
        }
        ChangeMapLoop(values);
    } else {
        throw std::runtime_error{"bad range"};
    }
    return {std::make_shared<StringAst>(), Signals::None};
}