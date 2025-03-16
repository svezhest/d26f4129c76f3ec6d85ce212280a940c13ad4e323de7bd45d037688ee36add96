#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(A1_MinMaxStructure, Example1) {
    std::string input = "10\nInsert(100)\nInsert(99)\nInsert(1)\nInsert(2)"
                        "\nGetMin\nGetMax\nInsert(1)\nGetMin\nGetMin\nGetMax\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1\n100\n1\n2\n99\n";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1_MinMaxStructure, SingleElement) {
    std::string input = "2\nInsert(42)\nGetMin\n";
    std::string output = run_solution_with_input(solution_main, input);
    EXPECT_EQ(trim_copy(output), "42");
}

TEST(A1_MinMaxStructure, SingleElementMax) {
    std::string input = "2\nInsert(42)\nGetMax\n";
    std::string output = run_solution_with_input(solution_main, input);
    EXPECT_EQ(trim_copy(output), "42");
}

TEST(A1_MinMaxStructure, DuplicateElements) {
    std::string input = "4\nInsert(5)\nInsert(5)\nGetMin\nGetMin\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "5\n5";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1_MinMaxStructure, MultipleOperations) {
    std::string input =
        "6\nInsert(10)\nInsert(20)\nInsert(5)\nGetMin\nGetMax\nGetMin\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "5\n20\n10";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1_MinMaxStructure, SmokeTest) {
    std::string input = "4\nInsert(5)\nInsert(3)\nGetMin\nGetMax\n";
    std::string output = run_solution_with_input(solution_main, input);
    EXPECT_EQ(trim_copy(output), "3\n5");
}
