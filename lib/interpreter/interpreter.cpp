#include "interpreter.h"

void get_ans(Parser& parse, std::ostream& out) {
    auto final_answer = parse.eval(out);
    out << MakeString(final_answer, parse.values, out);
}

bool interpret(std::istream& input, std::ostream& out) {
    std::string text;
    std::string res;
    while (std::getline(input, text)) {
        res += text + '\n';
    }
    Lexer lex_(std::move(res));
    Parser parser(std::move(lex_), out);
    try {
        get_ans(parser, out);
    } catch(std::runtime_error error) {
        out << error.what() << '\n';
        return false;
    }
    return true;
}