#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(C1Test, Example) {
    string input = "5 5\n1 2\n2 3\n3 4\n3 5\n1 5\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(C1Test, SingleEdge) {
    string input = "2 1\n1 2\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(C1Test, NoEdges) {
    string input = "3 0\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}