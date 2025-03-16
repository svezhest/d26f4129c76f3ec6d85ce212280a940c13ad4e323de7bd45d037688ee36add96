#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(G3Test, Example) {
    std::string input = "4 6\n2 3 4 5\n1 3 2 2 5 2\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2\n1 1 2\n2 3 5";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(G3Test, NoValidPair) {
    std::string input = "1 2\n5\n1 2\n"; // a=5, b=[1,2] -> no b_j > 5
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(G3Test, DuplicateTemperaments) {
    std::string input = "2 5\n2 3\n1 2 2 2 4\n";
    std::string output = run_solution_with_input(solution_main, input);
    // One of the reindeer should be assigned
    ASSERT_FALSE(trim_copy(output).empty());
    int count = std::stoi(trim_copy(output).substr(0, trim_copy(output).find('\n')));
    EXPECT_GE(count, 1) << "Expected at least one assignment";
    EXPECT_LE(count, 2) << "Expected at most two assignments";
}

TEST(G3Test, EdgeValues) {
    std::string input = "2 4\n3 5\n3 4 5 6\n";
    // a=3: needs b < 3 (none, since 3==3 not <3) and b > 3 → no valid pair for a=3
    // a=5: needs b < 5 → 3,4; b > 5 → 6 → can be assigned
    std::string output = run_solution_with_input(solution_main, input);
    ASSERT_FALSE(trim_copy(output).empty());
    int count = std::stoi(trim_copy(output).substr(0, trim_copy(output).find('\n')));
    EXPECT_EQ(count, 1) << "Only a=5 should be assignable";
}

TEST(G3Test, SameStubbornness) {
    std::string input = "3 6\n2 2 2\n1 1 3 3 4 4\n";
    std::string output = run_solution_with_input(solution_main, input);
    ASSERT_FALSE(trim_copy(output).empty());
    int count = std::stoi(trim_copy(output).substr(0, trim_copy(output).find('\n')));
    EXPECT_EQ(count, 2) << "Should assign 2 reindeer, one for each b<2 elf";
}


