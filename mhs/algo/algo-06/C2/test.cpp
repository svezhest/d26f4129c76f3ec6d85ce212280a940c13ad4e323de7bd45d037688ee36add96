#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(C2Test, ExampleN4) {
    std::string input = "4\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1 1 1 1\n2 1 1\n2 2\n3 1\n4";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(C2Test, N1) {
    std::string input = "1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(C2Test, N2) {
    std::string input = "2\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1 1\n2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}