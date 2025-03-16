#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

// Test case 1: n = 4 → [1, 3]
TEST(B1Test, Case4) {
    string input = "4\n";
    string output = run_solution_with_input(solution_main, input);
    // Output should be:
    // 2
    // 1 3
    string expected = "2\n1 3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Test case 2: n = 6 → [1, 2, 3]
TEST(B1Test, Case6) {
    string input = "6\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "3\n1 2 3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Test case 3: n = 1
TEST(B1Test, Case1) {
    string input = "1\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "1\n1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}