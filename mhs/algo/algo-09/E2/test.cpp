#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(E2Test, Example1) {
    string input = "2 2\n0 5\n7 10\n1 6\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "1 0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(E2Test, Example2) {
    string input = "1 3\n-10 10\n-100 100 0\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "0 0 1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}