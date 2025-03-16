#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(B1_QuickSortDepth, Example1) {
    std::string input = "6\n1 3 2 4 5 6\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1_QuickSortDepth, Example2) {
    std::string input = "6\n1 1 2 1 1 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1_QuickSortDepth, SingleElement) {
    std::string input = "1\n42\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1_QuickSortDepth, TwoElementsSorted) {
    std::string input = "2\n1 2\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1_QuickSortDepth, TwoElementsReverse) {
    std::string input = "2\n2 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1_QuickSortDepth, AllEqualElements) {
    std::string input = "5\n3 3 3 3 3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1_QuickSortDepth, DecreasingOrder) {
    std::string input = "4\n4 3 2 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1_QuickSortDepth, IncreasingOrder) {
    std::string input = "4\n1 2 3 4\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1_QuickSortDepth, SmokeTest) {
    std::string input = "3\n2 1 3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}