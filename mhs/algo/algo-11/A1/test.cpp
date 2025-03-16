#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(A1Test, Example) {
    string input = "3 3\n1 2\n2 3\n3 1\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1Test, NoTriangles) {
    string input = "4 3\n1 2\n2 3\n3 4\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1Test, TwoTriangles) {
    string input = "5 7\n1 2\n2 3\n3 1\n3 4\n4 5\n5 3\n1 4\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}