#include <lib/interpreter/interpreter.h>
#include <gtest/gtest.h>


TEST(OperTest, PlusTest) {
    std::string code = R"(
        x = 1
        y = 2
        z = x + y
        print(z)
    )";

    std::string expected = "3";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, BadPlusTest) {
    std::string code = R"(
        x = 1
        y = [1, 2, 3]
        z = x + y
        print(z)
    )";


    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
}

TEST(OperTest, IntMinusTest) {
    std::string code = R"(
        x = 1
        y = 2
        z = x - y
        print(z)
    )";

    std::string expected = "-1";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, IntLogicTest) {
    std::string code = R"(
        x = 1
        y = 2
        print(x < y)
        print(x > y)
        print(x == y)
        print(x != y)
        print(x >= 1)
        print(x <= y)
    )";

    std::string expected = "100111";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, IntOperTest) {
    std::string code = R"(
        x = 1
        y = 2
        print(x * y % 2)
        print(y * y / 2)
        print(y ^ 2 / 2)
    )";

    std::string expected = "022";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}


TEST(OperTest, StringLogicTest) {
    std::string code = R"(
        x = "str"
        y = "stra"
        print(x < y)
        print(x > y)
        print(x == y)
        print(x != y)
        print(x >= "str")
        print(x <= y)
    )";

    std::string expected = "100111";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, StringOperTest) {
    std::string code = R"(
        x = "astr"
        y = "str"
        print(x + y - y)
    )";

    std::string expected = "astr";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, StringOperTest2) {
    std::string code = R"(
        x = "str"
        y = "str"
        print(x * 2 - y)
    )";

    std::string expected = "str";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, NullTypeTest) {
    std::string code = R"(
        x = nil
        y = 1
        print(x == y)
        print(x != y)
    )";

    std::string expected = "01";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, ArrayOperTest) {
    std::string code = R"(
        x = y = [1, 2, 3]
        x = x + y
        print(x)
        print(y)
    )";

    std::string expected = "[1, 2, 3, 1, 2, 3][1, 2, 3]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, ArrayOperTest2) {
    std::string code = R"(
        x = y = [1, 2, 3]
        x + y
        print(x)
        print(x == y)
    )";

    std::string expected = "[1, 2, 3]1";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, StrNewStrTest) {
    std::string code = R"(
        y = x = "str"
        x = x + "s"
        print(x)
        print(y)
    )";

    std::string expected = "strsstr";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, StrSliceTest) {
    std::string code = R"(
        x = "str"
        print(x[0])
    )";

    std::string expected = "s";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, StrSliceTest2) {
    std::string code = R"(
        x = "str"
        print(x[0:2])
    )";

    std::string expected = "st";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, StrSliceTest3) {
    std::string code = R"(
        x = "str"
        print(x[1:2])
    )";

    std::string expected = "t";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, StrSliceTest4) {
    std::string code = R"(
        x = "str"
        print(x[-1])
    )";

    std::string expected = "r";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, StrSliceTest5) {
    std::string code = R"(
        x = "str"
        print(x[-3])
    )";

    std::string expected = "s";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, StrSliceTest6) {
    std::string code = R"(
        x = "str"
        print(x[-1:1])
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
}

TEST(OperTest, ArrayLogicTest) {
    std::string code = R"(
        x = y = [1, 2, 3]
        z = [3, 2, 1]
        print(x == y)
        print(x != z)
        print(x != y)
    )";

    std::string expected = "110";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, ArrayOperTest1) {
    std::string code = R"(
        x = y = [1, 2, 3]
        z = 2
        print(x * 2)
        print   (x)
    )";

    std::string expected = "[1, 2, 3, 1, 2, 3][1, 2, 3]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, ArraySliceTest1) {
    std::string code = R"(
        x = y = [1, 2, 3]
        print(x[0] == y[0])
        print(x[0])
    )";

    std::string expected = "11";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, ArraySliceTest2) {
    std::string code = R"(
        x = y = [1, 2, 3]
        print(x[0:2])
    )";

    std::string expected = "[1, 2]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, ArraySliceTest3) {
    std::string code = R"(
        x = y = [1, 2, 3]
        print(x[3:2])
    )";

    std::string expected = "[1, 2]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
}

TEST(OperTest, ArraySliceTest4) {
    std::string code = R"(
        x = y = [1, 2, 3]
        print(x[1:4])
    )";

    std::string expected = "[1, 2]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
}

TEST(OperTest, ArraySliceTest5) {
    std::string code = R"(
        x = y = [1, 2, 3]
        print(x[-1])
    )";

    std::string expected = "3";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, NumOps) {
    std::string code = R"(
        print(!1)
    )";

    std::string expected = "0";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(OperTest, Task) {
    std::string code = R"(
        print(!1)
    )";

    std::string expected = "0";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

