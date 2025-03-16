#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(E2Test, Example1) {
    std::string input = "2\n20\n004\n66\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "66220004";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(E2Test, SinglePiece) {
    std::string input = "3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}