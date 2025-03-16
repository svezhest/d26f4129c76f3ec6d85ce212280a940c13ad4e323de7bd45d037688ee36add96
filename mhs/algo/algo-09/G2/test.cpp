#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(G2Test, SingleA) {
    string input = "1 1\na: 0\n0\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "a";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(G2Test, Abacabad) {
    string input = "4 14\na: 0\nb: 10\nc: 110\nd: 111\n01001100100111\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "abacabad";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}