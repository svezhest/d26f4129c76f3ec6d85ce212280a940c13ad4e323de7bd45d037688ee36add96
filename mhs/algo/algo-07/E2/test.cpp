#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(E2Test, SampleTestCase) {
    std::string input = "4\n3 6 5 12\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Single element
TEST(E2Test, SingleElement) {
    std::string input = "1\n5\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// All primes, no divisibility
TEST(E2Test, AllPrimes) {
    std::string input = "4\n2 3 5 7\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Strict chain: 2→4→8→16
TEST(E2Test, StrictChain) {
    std::string input = "4\n2 4 8 16\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "4";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// No valid chain longer than 1
TEST(E2Test, NoChain) {
    std::string input = "3\n3 5 7\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Multiple chains: 2,3,6,12 → max length 3 (e.g. 2→6→12)
TEST(E2Test, MultipleChains) {
    std::string input = "4\n2 3 6 12\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Reverse order but still valid subsequence
TEST(E2Test, ReverseOrder) {
    std::string input = "3\n12 6 3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1"; // In reverse order [12,6,3], no divisibility chain possible
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}
