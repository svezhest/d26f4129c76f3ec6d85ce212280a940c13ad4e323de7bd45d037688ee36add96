#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(H3Test, Example) {
    std::string input = "4\n1 1 1 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2\n1 2 1\n3 4 1\n";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(H3Test, TwoSubstances) {
    std::string input = "2\n3 4\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1\n1 2 3\n";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(H3Test, ThreeSubstances) {
    std::string input = "3\n2 2 2\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3\n1 2 1\n1 3 1\n2 3 1\n";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(H3Test, ThreeSubstancesEqual) {
    std::string input = "3\n100 100 100\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3\n1 2 50\n1 3 50\n2 3 50\n";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(H3Test, ThreeSubstancesBestExtra) {
    std::string input = "3\n101 100 100\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3\n1 2 51\n1 3 50\n2 3 49\n";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(H3Test, ThreeSubstancesWorstExtra) {
    std::string input = "3\n100 100 101\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3\n1 2 50\n1 3 50\n2 3 50\n";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(H3Test, ThreeSubstancesBestLess) {
    std::string input = "3\n99 100 100\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3\n1 2 50\n1 3 49\n2 3 50\n";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}
