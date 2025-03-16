#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(F2Test, Example) {
    string input = "4 5\n1 2 3 5\n1 4\n1 5\n2 5\n3 3\n0 0\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "3 4 3 1 0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}