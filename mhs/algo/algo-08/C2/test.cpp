#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

// Test case: n=3, m=1, edge 1->2
TEST(C2Test, SampleTestCase) {
    string input = "3 1\n1 2\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Edge case: no dependencies
TEST(C2Test, NoDependencies) {
    string input = "2 0\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "2";  // 2! = 2
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// All ordered: 1->2->3
TEST(C2Test, ChainDependencies) {
    string input = "3 2\n1 2\n2 3\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "1";  // only one topological order
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}