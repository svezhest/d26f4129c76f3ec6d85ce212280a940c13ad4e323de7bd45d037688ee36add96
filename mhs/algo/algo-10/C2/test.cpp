#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(C2Test, Example1) {
    string input = "3 3 7\n1 2\n2 3\n3 1\nask 3 3\ncut 1 2\nask 1 2\ncut 1 3\nask 2 1\ncut 2 3\nask 3 1\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "YES\nYES\nNO\nNO";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(C2Test, SingleNodeAsk) {
    string input = "1 0 1\nask 1 1\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "YES";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}