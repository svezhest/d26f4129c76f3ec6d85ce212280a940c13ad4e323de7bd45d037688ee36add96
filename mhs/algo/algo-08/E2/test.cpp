#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

// Test case: ([)]
TEST(E2Test, Sample1) {
    string input = "([)]\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "[]";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Test case: {([(]{)})]
TEST(E2Test, Sample2) {
    string input = "{([(]{)})]\n";
    string output = run_solution_with_input(solution_main, input);
    // Expected: [({})] or similar valid sequence
    // We'll check validity and length
    output = trim_copy(output);
    EXPECT_EQ(output.size(), 6);  // [({})] has 6 chars
    // Basic validity: must be even, non-empty, start with opening
    if (!output.empty()) {
        EXPECT_TRUE(output[0] == '[' || output[0] == '(' || output[0] == '{');
    }
}

// Test case: ]{)[
TEST(E2Test, Sample3) {
    string input = "]{)[\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}