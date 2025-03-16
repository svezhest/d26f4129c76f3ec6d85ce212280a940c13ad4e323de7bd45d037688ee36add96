#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(E2Test, Example1) {
    string input = "10 3\n1 3\n3 7\n6 6\n";
    string output = run_solution_with_input(solution_main, input);
    double result = stod(output);
    double expected = 4.472135955;
    EXPECT_NEAR(result, expected, 1e-6);
}

TEST(E2Test, Example2) {
    string input = "12 3\n1 6\n5 3\n5 9\n";
    string output = run_solution_with_input(solution_main, input);
    double result = stod(output);
    double expected = 5.0;
    EXPECT_NEAR(result, expected, 1e-6);
}