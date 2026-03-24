#include <lib/interpreter/interpreter.h>
#include <gtest/gtest.h>

TEST(BranchTestSuite, SimpleIfTest) {
    std::string code = R"(
        cond = true
        if cond then
            print("true")
        end if
    )";

    std::string expected = "true";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(BranchTestSuite, SimpleElseIfTest) {
    std::string code = R"(
        cond = false
        if cond then
            print("true")
        else
            print("false")
        end if
    )";

    std::string expected = "false";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}


TEST(BranchTestSuite, ComplexIfTest) {
    std::string code = R"(
        v = 100 * 2 + 10 * 3 + 9
        if v == 30 then
            print(30)
        elseif v == 366 then
            print(366)
        elseif v == 239 then
            print(239)
        else
            print(0)
        end if
    )";

    std::string expected = "239";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}


TEST(BranchTestSuite, OneLineIfTest) {
    std::string code = "if 2 * 2 == 4 then print(\"2 * 2 == 4\") else print(\"omg\") end if";
    std::string expected = "2 * 2 == 4";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}


TEST(LoopTestSuit, ForLoop) {
    std::string code = R"(
        for i in range(0,5,1)
            print(i)
        end for
    )";

    std::string expected = "01234";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}


TEST(LoopTestSuit, WhileLoop) {
    std::string code = R"(
        s = "ITMO"
        while  len(s) < 12
            s = s * 2
        end while
        print(s)
    )";

    std::string expected = "ITMOITMOITMOITMO";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}


TEST(BranchTestSuite, LoopTest1) {
    std::string code = R"(
        a = "str"
        cond = false
        if cond then
            print("true")
        else
            a = a + "r"
            b = 0
            print(a)
        end if
        print(a)
        print(b)
    )";

    std::string expected = "strrstrrnil";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(BranchTestSuite, LoopTest2) {
    std::string code = R"(
        c = a = "str"
        cond = false
        if cond then
            print("true")
        else
            a = a + "r"
            b = 0
            print(a)
        end if
        print(a)
        print(c)
    )";

    std::string expected = "strrstrrstr";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(BranchTestSuite, LoopTest3) {
    std::string code = R"(
        c = a = [1, 2, 3]
        cond = false
        if cond then
            print("true")
        else
            push(a, 1)
            b = 0
            print(a)
        end if
        print(a)
        print(c)
    )";

    std::string expected = "[1, 2, 3, 1][1, 2, 3, 1][1, 2, 3, 1]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(BranchTestSuite, LoopTest4) {
    std::string code = R"(
        c = a = [1, 2, 3]
        cond = false
        if cond then
            o = 0
            print("true")
        else
            push(a, 1)
            b = 0
            print(b)
            print(o)
        end if
        print(a)
        print(c)
    )";

    std::string expected = "0nil[1, 2, 3, 1][1, 2, 3, 1]";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(BranchTestSuite, ContinueTest1) {
    std::string code = R"(
        i = 0
        while i < 5
            i = i + 1
            if (i == 3) then
                continue
            end if
            print(i)
        end while
    )";

    std::string expected = "1245";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(BranchTestSuite, BreakTest1) {
    std::string code = R"(
        cond = 1
        while cond
            print("true")
            break
        end while
    )";

    std::string expected = "true";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(BranchTestSuite, BreakTest2) {
    std::string code = R"(
        for i in range(1, 10, 1)
            print(i)
            break
        end for
    )";

    std::string expected = "1";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(BranchTestSuite, BreakTest3) {
    std::string code = R"(
        for i in range(1, 10, 1)
            print(i)
            if (i == 2) then
                break
            end if
        end for
    )";

    std::string expected = "12";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(BranchTestSuite, ReturnTest1) {
    std::string code = R"(
        for i in range(1, 10, 1)
            print(i)
            if (i == 2) then
                return 3
            end if
        end for
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
}

TEST(BranchTestSuite, ReturnTest2) {
    std::string code = R"(
        cond = 1
        while cond
            print("true")
            return 3
        end while
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
}

TEST(BranchTestSuite, ReturnTest3) {
    std::string code = R"(
        func = function()
            return 1
        end function

        print(func())
    )";

    std::string expected = "1";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(BranchTestSuite, NoReturnTest) {
    std::string code = R"(
        func = function()
        end function

        print(func())
    )";

    std::string expected = "0";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}