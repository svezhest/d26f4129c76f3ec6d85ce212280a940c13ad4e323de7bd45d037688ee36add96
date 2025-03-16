#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(B1Test, Example1) {
    string input = "3 3\n2 3 5\n1 2 3\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "NO\nYES\nYES";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1Test, Duplicates) {
    string input = "3 4\n1 2 2\n1 2 4 5\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "YES\nYES\nNO\nNO";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1Test, AllAbsent) {
    string input = "2 2\n10 20\n1 2\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "NO\nNO";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1Test, AllPresent) {
    string input = "2 2\n10 20\n10 20\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "YES\nYES";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}