#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(F2Test, Example) {
    string input = "6 6\n1 2\n3 2\n4 2\n2 5\n6 5\n4 6\n";
    string output = run_solution_with_input(solution_main, input);
    // Multiple valid orders; we'll check one possible
    string expected = "4 6 3 1 2 5";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(F2Test, Cycle) {
    string input = "3 3\n1 2\n2 3\n3 1\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "-1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}