#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(A1_SortPairs, Example1) {
    std::string input = "9\n3 2\n1 1\n2 1\n2 2\n3 2\n1 2\n1 2\n3 2\n2 3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2 6 7 3 4 9 1 5 8";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1_SortPairs, SingleElement) {
    std::string input = "1\n5 3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1_SortPairs, TwoElementsFirstDifferent) {
    std::string input = "2\n2 1\n1 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2 1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1_SortPairs, TwoElementsSecondDifferent) {
    std::string input = "2\n1 2\n1 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2 1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1_SortPairs, TwoElementsSameValues) {
    std::string input = "2\n1 1\n1 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1 2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1_SortPairs, SmokeTest) {
    std::string input = "3\n3 1\n1 2\n2 3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2 3 1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}