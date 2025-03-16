#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(A1Test, ZerosThenOnes) {
    string input = "8\n00000111\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "4 5";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1Test, AllZeros) {
    string input = "3\n000\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "2 3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1Test, AllOnes) {
    string input = "3\n111\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "-1 0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1Test, SingleZero) {
    string input = "1\n0\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "0 1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1Test, SingleOne) {
    string input = "1\n1\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "-1 0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}
