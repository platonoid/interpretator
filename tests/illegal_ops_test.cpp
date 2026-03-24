#include <string>
#include <vector>

#include <lib/interpreter/interpreter.h>
#include <gtest/gtest.h>


std::string kUnreachable = "239";


TEST(IllegalOperationsSuite, TypeMixing) {
    std::vector<std::string> values = {
        "123",
        "\"string\"",
        "[1, 2, 3]",
        "function() end function",
        "nil",
    };

    for (int a = 0; a < values.size(); ++a) {
        for (int b = a + 1; b < values.size(); ++b) {
            std::string res = "";
            res += "a = " + values[a] + "\n";
            res += "b = " + values[b] + "\n";
            res += "c = a + b\n";
            res += "print(239) // unreachable\n";

            std::ostringstream output;
            std::istringstream input(res);

            ASSERT_FALSE(interpret(input, output));
            ASSERT_FALSE(output.str().ends_with(kUnreachable));
        }
    }
}


TEST(IllegalOperationsSuite, ArgumentCountMismatch) {
    std::string code = R"(
        func = function(value) return 1 end function

        func(1, 2)

        print(239) // unreachable
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
    ASSERT_FALSE(output.str().ends_with(kUnreachable));
}

TEST(IllegalOperationsSuite, BadIfSyntaxis) {
    std::string code = R"(
        if (1)
            print(2)
        end if
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
}

TEST(IllegalOperationsSuite, BadFuncSyntaxis) {
    std::string code = R"(
        x = function(a)
            return a
        end function
        print(x)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
}
