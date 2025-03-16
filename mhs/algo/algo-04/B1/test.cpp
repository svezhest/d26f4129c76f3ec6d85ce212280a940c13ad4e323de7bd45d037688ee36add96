#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(B1_InsertionSort, Example1) {
    std::string input = "5\n2 2 1 1 2\n";
    std::string output = run_solution_with_input(solution_main, input);
    EXPECT_EQ(trim_copy(output), "7");
}

TEST(B1_InsertionSort, Example2) {
    std::string input = "1\n3\n";
    std::string output = run_solution_with_input(solution_main, input);
    EXPECT_EQ(trim_copy(output), "0");
}

TEST(B1_InsertionSort, Example3) {
    std::string input = "8\n8 8 7 1 1 2 8 2\n";
    std::string output = run_solution_with_input(solution_main, input);
    EXPECT_EQ(trim_copy(output), "20");
}

TEST(B1_InsertionSort, AlreadySorted) {
    std::string input = "4\n1 2 3 4\n";
    std::string output = run_solution_with_input(solution_main, input);
    EXPECT_EQ(trim_copy(output), "3");
}

TEST(B1_InsertionSort, ReverseSorted) {
    std::string input = "4\n4 3 2 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    EXPECT_EQ(trim_copy(output), "6");
}

TEST(B1_InsertionSort, TwoElements) {
    std::string input = "2\n2 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    EXPECT_EQ(trim_copy(output), "1");
}

TEST(B1_InsertionSort, SmokeTest) {
    std::string input = "3\n3 1 2\n";
    std::string output = run_solution_with_input(solution_main, input);
    EXPECT_EQ(trim_copy(output), "3");
}
