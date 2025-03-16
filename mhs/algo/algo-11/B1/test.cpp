#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(B1Test, TwoComponents) {
    string input = "4 2\n1 2\n3 4\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "2\n1 1 2 2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1Test, SingleComponent) {
    string input = "3 2\n1 2\n2 3\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "1\n1 1 1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1Test, IsolatedNodes) {
    string input = "3 0\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "3\n1 2 3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}