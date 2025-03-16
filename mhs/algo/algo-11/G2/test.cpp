#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(G2Test, Example) {
    string input = "4 4\n2 1\n3 2\n2 3\n4 3\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(G2Test, SingleSCC) {
    string input = "3 3\n1 2\n2 3\n3 1\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}