#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(D2Test, Example) {
    string input = "5\n123 666 314 666 434\n5\n1 5 314\n1 5 578\n2 4 666\n4 4 713\n1 1 123\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "10101";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(D2Test, ValueNotPresent) {
    string input = "3\n10 20 30\n2\n1 5 40\n1 2 15\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "00";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(D2Test, SingleBlock) {
    string input = "4\n100 200 300 400\n3\n2 2 200\n1 1 100\n4 4 500\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "110";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}