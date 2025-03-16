#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(B2Test, Example) {
    string input = "4 4\n1 3\n1 2 1\n3 4 5\n3 2 2\n4 1 4\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B2Test, NoPath) {
    string input = "2 0\n1 2\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "-1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}