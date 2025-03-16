#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(D2Test, Example1) {
    std::string input = "3\n10 20 30\n50 20 30\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1 3 2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(D2Test, Example2) {
    std::string input = "5\n10 20 1 30 30\n3 3 3 2 3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3 2 5 1 4";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}