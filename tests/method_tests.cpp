#include <lib/interpreter/interpreter.h>
#include <gtest/gtest.h>


TEST(MethodTests, ArraySlicesTest) {
    std::string code = R"(
        x = [1, 2, 3]
        print(x[0])
    )";

    std::string expected = "1";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, StringSlicesTest) {
    std::string code = R"(
        x = "str"
        c = x[0]
        print(c)
    )";

    std::string expected = "s";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, AbsIntTest) {
    std::string code = R"(
        print(abs(-1))
    )";

    std::string expected = "1";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, AbsFloatTest1) {
    std::string code = R"(
        print(abs(-1.000001))
    )";

    std::string expected = "1.000001";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}


TEST(MethodTests, AbsFloatTest2) {
    std::string code = R"(
        print(abs(-1e13))
    )";

    std::string expected = "10000000000000";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, CeilFloatTest1) {
    std::string code = R"(
        print(ceil(1.0))
    )";

    std::string expected = "1";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, FloorFloatTest1) {
    std::string code = R"(
        print(floor(1.0004000))
    )";

    std::string expected = "1";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, RoundFloatTest1) {
    std::string code = R"(
        print(round(1.56))
    )";

    std::string expected = "2";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, RoundFloatTest2) {
    std::string code = R"(
        print(round(-1.56))
    )";

    std::string expected = "-2";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, RoundFloatTest3) {
    std::string code = R"(
        print(round(-1.0001e3))
    )";

    std::string expected = "-1000";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}


TEST(MethodTests, SqrtTest1) {
    std::string code = R"(
        print(sqrt(4))
    )";

    std::string expected = "2";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, SqrtTest2) {
    std::string code = R"(
        print(sqrt(4.000000))
    )";

    std::string expected = "2";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, ParseNum1) {
    std::string code = R"(
        print(parse_num("str"))
    )";

    std::string expected = "nil";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, ParseNum2) {
    std::string code = R"(
        print(parse_num("123"))
    )";

    std::string expected = "123";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, ToString1) {
    std::string code = R"(
        print(to_string(123))
    )";

    std::string expected = "123";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, ToString2) {
    std::string code = R"(
        print(to_string("str"))
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
}

TEST(MethodTests, LenTest1) {
    std::string code = R"(
        print(len("str"))
    )";

    std::string expected = "3";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, LenTest2) {
    std::string code = R"(
        print(len(123))
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
}

TEST(MethodTests, LenTest3) {
    std::string code = R"(
        print(len([1, 2, 3]))
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "3");
}

TEST(MethodTests, LenTest4) {
    std::string code = R"(
        c = [1, 2, 3]
        print(len(c))
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "3");
}

TEST(MethodTests, LowerAndUpperTest) {
    std::string code = R"(
        c = "STR"
        print(upper(c) == c)
        print(lower(c) != c)
        print(lower(c))
    )";

    std::string expected = "11str";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, SplitTest) {
    std::string code = R"(
        c = "S|T|R"
        print(split(c, "|"))
    )";

    std::string expected = "[S, T, R]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, JoinTest) {
    std::string code = R"(
        c = ["S", "T", "R"]
        print(join(c, "|"))
    )";

    std::string expected = "S|T|R";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, ReplaceTest) {
    std::string code = R"(
        print(replace("avova", "a", "b"))
    )";

    std::string expected = "bvovb";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, RangeTest) {
    std::string code = R"(
        print(range(1, 3, 1))
    )";

    std::string expected = "[1, 2]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, RangeTest2) {
    std::string code = R"(
        print(range(1, -3, -1))
    )";

    std::string expected = "[1, 0, -1, -2]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}
//try

TEST(MethodTests, PushTest) {
    std::string code = R"(
        p = [1, 2, 3]
        push(p, 2)
        print(p)
    )";

    std::string expected = "[1, 2, 3, 2]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, PopTest) {
    std::string code = R"(
        p = [1, 2, 3]
        pop(p)
        print(p)
    )";

    std::string expected = "[1, 2]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, InsertTest) {
    std::string code = R"(
        p = [1, 2, 3]
        insert(p, 1, 14)
        print(p)
    )";

    std::string expected = "[1, 14, 2, 3]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, BadInsertTest) {
    std::string code = R"(
        p = [1, 2, 3]
        insert(p, "setwqtw", 14)
        print(p)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
}

TEST(MethodTests, RemoveTest) {
    std::string code = R"(
        p = [1, 2, 3]
        remove(p, 1)
        print(p)
    )";

    std::string expected = "[1, 3]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, BadRemoveTest) {
    std::string code = R"(
        p = [1, 2, 3]
        remove(p, "setwqtw")
        print(p)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
}

TEST(MethodTests, SortTest1) {
    std::string code = R"(
        p = [3, 2, 1]
        sort(p)
        print(p)
    )";

    std::string expected = "[1, 2, 3]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, SortTest2) {
    std::string code = R"(
        p = [3, 2, 1, "1"]
        sort(p)
        print(p)
    )";

    std::string expected = "[1, 2, 3, 1]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(MethodTests, StackTraceTest) {
    std::string code = R"(
        p = [3, 2, 1, "1"]
        a = 1
        b = 2
        stacktrace()
    )";

    std::string expected = "b = 2\na = 1\np = [3, 2, 1, 1]\n";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}