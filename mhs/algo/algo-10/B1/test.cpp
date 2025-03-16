#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(B1Test, Example1) {
    string input = "1\n2\n0\n1\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1Test, Example2) {
    string input = "1\n4\n0 1 2\n3 2 1\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "2 3 4";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1Test, Example3) {
    string input = "1\n4\n0 1 2\n1 3 2\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "2 2 4";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1Test, ThreeTests) {
    string input = "3\n2\n0\n1\n4\n0 1 2\n3 2 1\n4\n0 1 2\n1 3 2\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "2\n2 3 4\n2 2 4";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}