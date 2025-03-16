#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(E3_QuickSelect, Example) {
    std::string input = "6 3\n239 13\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "197852696";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(E3_QuickSelect, FirstElement) {
    std::string input = "5 1\n1 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    // With seed 1,1, all elements are 0, so the 1st smallest is 0
    std::string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(E3_QuickSelect, LastElement) {
    std::string input = "5 5\n1 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    // With seed 1,1, all elements are 0, so the 5th smallest is 0
    std::string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(E3_QuickSelect, SingleElement) {
    std::string input = "1 1\n1 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    // With seed 1,1, the single element is 0
    std::string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(E3_QuickSelect, SmokeTest) {
    std::string input = "10 5\n239 13\n";
    std::string output = run_solution_with_input(solution_main, input);
    // This is just a basic test to ensure the program runs
    // We'll check that the output is a reasonable number
    uint32_t result = std::stoul(trim_copy(output));
    EXPECT_TRUE(result > 0 && result < 4000000000);
}