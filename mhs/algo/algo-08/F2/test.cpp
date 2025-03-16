#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

// Test case: AAAAAAAAAABABABCCD
TEST(F2Test, Sample1) {
    string input = "AAAAAAAAAABABABCCD\n";
    string output = run_solution_with_input(solution_main, input);
    // Expected: e.g. "9(A)3(AB)CCD" or similar
    output = trim_copy(output);
    EXPECT_LE(output.size(), 12);  // compressed should be shorter than 18, and 12 is optimal
}

// Test case: NEERCYESYESYESNEERCYESYESYES
TEST(F2Test, Sample2) {
    string input = "NEERCYESYESYESNEERCYESYESYES\n";
    string output = run_solution_with_input(solution_main, input);
    output = trim_copy(output);
    // Expected: e.g. "2(NEERC3(YES))"
    EXPECT_LE(output.size(), 15);  // original is 27
}