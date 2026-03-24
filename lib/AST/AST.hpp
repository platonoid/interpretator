#include <iostream>
#include <vector>
#include <unordered_map>
#include <memory>
#include <variant>
#include "Lexer/Lexer.hpp"

struct ArrayAst;

struct FuncAst;

struct NullAst;

struct StringAst;

using Value = std::variant<double, std::shared_ptr<StringAst>, ArrayAst*, FuncAst*, std::shared_ptr<NullAst>>;

enum class Signals {
    None,
    Break,
    Continue,
    Return
};

using Result = std::pair<Value, Signals>;

using Stack = std::vector<std::unordered_map<std::string, Value>>;

using StringPtr = std::shared_ptr<StringAst>;

struct AstNode {
    virtual ~AstNode() = default;

    virtual Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os) = 0;
};

struct RootAstNode : AstNode {
    std::vector<std::unique_ptr<AstNode>> nodes_;

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os) override;
};

struct ExprAST : public AstNode {
    virtual ~ExprAST() = default;

    virtual Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os);

    virtual std::unique_ptr<ExprAST> copy(std::vector<std::unordered_map<std::string, Value>>& values) = 0;
};

struct StatementAST : public AstNode {
    virtual ~StatementAST() = default;

    virtual Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os);
};

struct NullAst : public ExprAST {
    NullAst() {}

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os);

    virtual std::unique_ptr<ExprAST> copy(std::vector<std::unordered_map<std::string, Value>>& values);
};

struct NumAst : public ExprAST {
    double value_ = 0;

    NumAst(double& value) : value_(value) {}

    NumAst(std::string&& value);

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os);

    virtual std::unique_ptr<ExprAST> copy(std::vector<std::unordered_map<std::string, Value>>& values);
};

bool isEscSeqstring(const std::string& str);

struct StringAst : public ExprAST {
    std::string value_ = "";

    StringAst(std::string&& value);

    StringAst() {}

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os);

    virtual std::unique_ptr<ExprAST> copy(std::vector<std::unordered_map<std::string, Value>>& values);
};

struct VariableAst : public ExprAST {
    std::string key_ = " ";

    VariableAst(std::string&& key_) : key_(std::move(key_)) {}

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os);
    
    std::unique_ptr<ExprAST> copy(std::vector<std::unordered_map<std::string, Value>>& values);
};

struct ArrayAst : public ExprAST {
    std::vector<std::shared_ptr<ExprAST>> list_ {};

    ArrayAst() {}

    ArrayAst(std::vector<std::shared_ptr<ExprAST>>&& list) : list_(std::move(list)) {}

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os) override {
        return {this, Signals::None};
    }

    virtual std::unique_ptr<ExprAST> copy(std::vector<std::unordered_map<std::string, Value>>& values) override;
};

std::string MakeString(Value val, std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os);

struct ExprStatementAst : ExprAST {
    virtual Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os);

    virtual std::unique_ptr<ExprAST> copy(std::vector<std::unordered_map<std::string, Value>>& values);
};

struct BreakAst : public ExprStatementAst {
    BreakAst() {}

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os) override;

    std::unique_ptr<ExprAST> copy(std::vector<std::unordered_map<std::string, Value>>& values) override;
};

struct ContinueAst : public ExprStatementAst {
    ContinueAst() {}

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os) override;

    std::unique_ptr<ExprAST> copy(std::vector<std::unordered_map<std::string, Value>>& values) override;
};

struct ReturnAst : public ExprStatementAst {
    std::unique_ptr<ExprAST> value_;

    ReturnAst() {}

    ReturnAst(std::unique_ptr<ExprAST>&& value) : value_(std::move(value)) {}

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os) override;

    std::unique_ptr<ExprAST> copy(std::vector<std::unordered_map<std::string, Value>>& values) override;
};


struct IfAst : public StatementAST {
    std::unique_ptr<ExprAST> cond_;
    std::vector<std::unique_ptr<AstNode>> args_;
    std::vector<std::unique_ptr<AstNode>> elseifs_;
    std::vector<std::unique_ptr<AstNode>> else_;

    IfAst(std::unique_ptr<ExprAST>&& cond, std::vector<std::unique_ptr<AstNode>>&& args, std::vector<std::unique_ptr<AstNode>>&& elseifs,
        std::vector<std::unique_ptr<AstNode>>&& elses) : cond_(std::move(cond)), args_(std::move(args)),
        elseifs_(std::move(elseifs)), else_(std::move(elses)) {}

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os);
};

struct WhileAst : public StatementAST {
    std::unique_ptr<ExprAST> cond_;
    std::vector<std::unique_ptr<AstNode>> args_;

    WhileAst(std::unique_ptr<ExprAST>&& cond, std::vector<std::unique_ptr<AstNode>>&& args)
        : cond_(std::move(cond)), args_(std::move(args)) {}

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os);
};

struct ForAst : public StatementAST {
    std::string variable_;
    std::unique_ptr<ExprAST> array_;
    std::vector<std::unique_ptr<AstNode>> args_;
    
    ForAst(std::string&& var, std::unique_ptr<ExprAST>&& arr,
            std::vector<std::unique_ptr<AstNode>>&& args) : variable_(std::move(var)),
            array_(std::move(arr)), args_(std::move(args)) {}

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os);
};

struct FuncAst : public ExprAST {
    std::vector<std::string> before_args;
    std::vector<std::unique_ptr<AstNode>> args_;

    FuncAst(std::vector<std::string>&& before_arg, std::vector<std::unique_ptr<AstNode>>&& args) 
        : before_args(std::move(before_arg)), args_(std::move(args)) {}

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os) override {
        return {this, Signals::None};
    }

    virtual std::unique_ptr<ExprAST> copy(std::vector<std::unordered_map<std::string, Value>>& values) override {
        return std::unique_ptr<NullAst>();
    }
};

struct CallAst : public ExprAST {
    std::string func_;
    std::vector<std::unique_ptr<ExprAST>> args_;
    std::unique_ptr<ExprAST> pointer_to_func_;

    CallAst(std::string& func_, std::vector<std::unique_ptr<ExprAST>>&& argument)
        : func_(func_), args_(std::move(argument)) {
    }

    CallAst(std::unique_ptr<ExprAST>&& func_, std::vector<std::unique_ptr<ExprAST>>&& argument)
        : pointer_to_func_(std::move(func_)), args_(std::move(argument)) {
    }

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os) override;

    virtual std::unique_ptr<ExprAST> copy(std::vector<std::unordered_map<std::string, Value>>& values) override {
        return std::make_unique<NullAst>();
    };
};

class BinaryOPAst : public ExprAST {
public:
    std::unique_ptr<ExprAST> first_value_;
    std::unique_ptr<ExprAST> second_value_;
    Types oper_;
    BinaryOPAst(Types operation,
        std::unique_ptr<ExprAST>&& first_value, std::unique_ptr<ExprAST>&& second_value)
        : oper_(operation), first_value_(std::move(first_value)), second_value_(std::move(second_value)) {
        }

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os);

    virtual std::unique_ptr<ExprAST> copy(std::vector<std::unordered_map<std::string, Value>>& values);
};

struct LeftUnaryOpAst : public ExprAST {
    std::unique_ptr<ExprAST> value_;
    Types oper_;

    LeftUnaryOpAst(Types operation,
    std::unique_ptr<ExprAST>&& value)
    : oper_(operation), value_(std::move(value)) {}

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os);

    virtual std::unique_ptr<ExprAST> copy(std::vector<std::unordered_map<std::string, Value>>& values);
};

struct IndexOpAst : public ExprAST {
    std::unique_ptr<ExprAST> value_;
    std::string oper_ = "";

    IndexOpAst(std::string operation,
    std::unique_ptr<ExprAST>&& value)
    : oper_(operation), value_(std::move(value)) {}

    Result eval(std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os);

    virtual std::unique_ptr<ExprAST> copy(std::vector<std::unordered_map<std::string, Value>>& values);
};

void ChangeFuncMap(std::vector<std::unordered_map<std::string, Value>>& maps);

void ChangeMapLoop(std::vector<std::unordered_map<std::string, Value>>& maps);

bool IsMore(Value str1, Value str2, std::vector<std::unordered_map<std::string, Value>>& values, std::ostream& os);
