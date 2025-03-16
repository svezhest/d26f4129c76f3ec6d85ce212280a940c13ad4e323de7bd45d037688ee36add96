#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

// Test case 1: Example 1 — [1,3], [2,5], [3,6] → point at 3
TEST(C1Test, Example1) {
    string input = "3\n1 3\n2 5\n3 6\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "1\n3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Test case 2: Example 2 — [4,7], [1,3], [2,5], [5,6] → points at 3 and 6
TEST(C1Test, Example2) {
    string input = "4\n4 7\n1 3\n2 5\n5 6\n";
    string output = run_solution_with_input(solution_main, input);
    // Output: 2\n3 6 (order may vary, but we output in order)
    string expected = "2\n3 6";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}