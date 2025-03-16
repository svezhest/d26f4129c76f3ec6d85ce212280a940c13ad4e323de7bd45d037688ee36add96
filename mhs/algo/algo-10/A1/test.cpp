#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(A1Test, Example1) {
    string input = "4 4\n1 2 1\n2 3 2\n3 4 5\n4 1 4\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "7";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1Test, SingleEdge) {
    string input = "2 1\n1 2 10\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "10";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1Test, ThreeNodesChain) {
    string input = "3 3\n1 2 1\n2 3 2\n1 3 4\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}