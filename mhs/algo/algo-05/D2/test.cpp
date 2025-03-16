#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(D2_KBest, Example) {
    std::string input = "3\n2\n1 1\n1 2\n1 3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1 2";
    // The expected output could also be "2 1" since order doesn't matter
    // But the problem says to output in any order, so we'll check for both possibilities
    EXPECT_TRUE(trim_copy(output) == trim_copy(expected) || trim_copy(output) == "2 1");
}

TEST(D2_KBest, SingleJewel) {
    std::string input = "1\n1\n5 3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(D2_KBest, AllJewels) {
    std::string input = "2\n2\n1 1\n2 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    // Either order is acceptable
    EXPECT_TRUE(trim_copy(output) == "1 2" || trim_copy(output) == "2 1");
}

TEST(D2_KBest, BetterValue) {
    std::string input = "3\n2\n3 1\n1 1\n1 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    // The jewel with value 3 and weight 1 has the best ratio (3.0)
    // Among the other two, any can be chosen (both have ratio 1.0)
    // So the output should contain jewel 1 and either jewel 2 or 3
    std::string result = trim_copy(output);
    bool correct = (result == "1 2" || result == "2 1" || result == "1 3" || result == "3 1");
    EXPECT_TRUE(correct);
}

TEST(D2_KBest, BetterRatio) {
    std::string input = "3\n2\n2 2\n1 1\n3 6\n";
    std::string output = run_solution_with_input(solution_main, input);
    // Ratios: jewel 1: 1.0, jewel 2: 1.0, jewel 3: 0.5
    // So we should choose jewels 1 and 2
    std::string result = trim_copy(output);
    EXPECT_TRUE(result == "1 2" || result == "2 1");
}

TEST(D2_KBest, SmokeTest) {
    std::string input = "4\n2\n1 1\n2 3\n3 2\n4 4\n";
    std::string output = run_solution_with_input(solution_main, input);
    // This is just a basic test to ensure the program runs
    // We'll check that the output has exactly 2 numbers
    std::string result = trim_copy(output);
    size_t space_pos = result.find(' ');
    bool has_one_space = space_pos != std::string::npos && result.find(' ', space_pos + 1) == std::string::npos;
    EXPECT_TRUE(has_one_space);
}