#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(C1Test, Example) {
    string input = "5\n10 1 10 3 4\n4\n1 10\n2 9\n3 4\n2 2\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "5\n2\n2\n0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(C1Test, OutOfRange) {
    string input = "3\n10 20 30\n2\n1 5\n50 100\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "0\n0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(C1Test, AllSame) {
    string input = "4\n5 5 5 5\n2\n5 5\n4 6\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "4\n4";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}