#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(A1Test, Example) {
    string input = "5 5\n1 2\n2 3\n3 4\n5 3\n1 5\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "16";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1Test, TwoNodes) {
    string input = "2 1\n1 2\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}