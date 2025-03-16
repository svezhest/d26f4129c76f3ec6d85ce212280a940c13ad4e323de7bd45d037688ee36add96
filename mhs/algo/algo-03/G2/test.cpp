#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(G2Test, Example1) {
    string input = "5 3\n4\n1 3 4\n2 4 5\n3 2 3\n1 5 5\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "1 1 2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(G2Test, Example2) {
    string input = "5 3\n3\n1 1 5\n2 2 4\n1 3 3\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "3 2 0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}