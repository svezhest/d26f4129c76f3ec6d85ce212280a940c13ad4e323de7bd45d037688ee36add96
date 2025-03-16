#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(C2Test, Example) {
    string input = "4 4\n1 3\n1 2 1\n3 4 5\n3 2 2\n4 1 4\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "3\n1 2 3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(C2Test, DirectEdge) {
    string input = "2 1\n1 2\n1 2 5\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "5\n1 2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}