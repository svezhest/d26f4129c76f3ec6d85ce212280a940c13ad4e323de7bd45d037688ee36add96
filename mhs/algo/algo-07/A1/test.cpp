#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(A1Test, SampleTestCase1) {
    std::string input = "2\n1 2\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1Test, SampleTestCase2) {
    std::string input = "2\n2 -1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1Test, SampleTestCase3) {
    std::string input = "3\n-1 2 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Edge case: single step
TEST(A1Test, SingleStep) {
    std::string input = "1\n5\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "5";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// All negative: must still pick the "least bad" path
TEST(A1Test, AllNegative) {
    std::string input = "4\n-5 -2 -10 -1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "-3"; // -5 + (-1) = -6; -2 + (-1) = -3 → best is -3
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Alternating signs
TEST(A1Test, AlternatingSigns) {
    std::string input = "5\n10 -5 10 -5 10\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "30"; // 10 + 10 + 10 = 30 (steps 1,3,5)
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Best path uses 2-step jump to skip negative
TEST(A1Test, SkipNegativeWithJump) {
    std::string input = "4\n1 -10 5 6\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "12"; // 1 + 5 + 6 = 12 (skip step 2)
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Large numbers
TEST(A1Test, LargeNumbers) {
    std::string input = "3\n10000 10000 10000\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "30000";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}
