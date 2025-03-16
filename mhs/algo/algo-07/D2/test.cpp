#include "test_utils.hpp"
#include <gtest/gtest.h>
#include <sstream>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(D2Test, SampleTestCase) {
    std::string input = "7\n8\n10\n43\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "7\n1\n3\n3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// n = 1 → 1³
TEST(D2Test, NEquals1) {
    std::string input = "1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// n = 2 → 1³ + 1³
TEST(D2Test, NEquals2) {
    std::string input = "2\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// n = 8 → 2³
TEST(D2Test, NEquals8) {
    std::string input = "8\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// n = 9 → 8 + 1
TEST(D2Test, NEquals9) {
    std::string input = "9\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// n = 29 → 27 + 1 + 1
TEST(D2Test, NEquals29) {
    std::string input = "29\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// n = 46 → 27 + 8 + 8 + 1 + 1 + 1 = 6
TEST(D2Test, NEquals46) {
    std::string input = "46\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "6";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// n = 46656 → 36³
TEST(D2Test, NEquals46656) {
    std::string input = "46656\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Multiple test: edge + large
TEST(D2Test, MultipleLarge) {
    std::string input = "1\n46656\n2\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1\n1\n2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}
