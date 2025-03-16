#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(E2Test, CycleExists) {
    string input = "2 2\n1 2\n2 1\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "YES\n1 2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(E2Test, NoCycle) {
    string input = "3 3\n1 2\n2 3\n1 3\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "NO";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}