#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(H2Test, SingleChar) {
    string input = "a\n";
    string output = run_solution_with_input(solution_main, input);
    // Expected: "1 1\na: 0\n0"
    string expected = "1 1\na: 0\n0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(H2Test, Abacabad) {
    string input = "abacabad\n";
    string output = run_solution_with_input(solution_main, input);
    // Expected: "4 14\na: 0\nb: 10\nc: 110\nd: 111\n01001100100111"
    string expected = "4 14\na: 0\nb: 10\nc: 110\nd: 111\n01001100100111";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}