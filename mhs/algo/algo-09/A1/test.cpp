#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

// Test case 1: Example 1 — should output "2 1"
TEST(A1Test, Example1) {
    string input = "2\n1 10\n10 20\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "2 1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Test case 2: Example 2 — no rest possible
TEST(A1Test, Example2) {
    string input = "2\n10 10\n10 10\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "-1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Test case 3: Single dwarf
TEST(A1Test, SingleDwarf) {
    string input = "1\n5\n10\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}
