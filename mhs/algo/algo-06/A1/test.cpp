#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(A1Test, SampleTestCase) {
    std::string input = "9\n2 2 2 3 2 3 4 3 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "0 1 2 3 3 5 6 6 0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1Test, SingleElementTest) {
    std::string input = "1\n50\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1Test, AllSameValuesTest) {
    std::string input = "4\n3 3 3 3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "0 1 2 3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1Test, DescendingOrderTest) {
    std::string input = "3\n3 2 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "0 0 0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(A1Test, InsertMinAndMaxTest) {
    std::string input = "5\n1 100 1 100 50\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "0 1 1 3 2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}
