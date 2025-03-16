#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(D2Test, ExamplePathExists) {
    string input = "4 5 1 3\n1 2\n2 4\n2 1\n4 3\n4 1\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "1 2 4 3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(D2Test, NoPath) {
    string input = "4 5 3 1\n1 2\n2 4\n2 1\n4 3\n4 1\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "-1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}