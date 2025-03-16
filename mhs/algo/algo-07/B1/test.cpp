#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(B1Test, SampleTestCase1) {
    std::string input = "1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "0\n1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1Test, SampleTestCase2) {
    std::string input = "5\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3\n1 2 4 5";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// N = 2: only one operation: +1
TEST(B1Test, NEquals2) {
    std::string input = "2\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1\n1 2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// N = 3: best is ×3 in one move
TEST(B1Test, NEquals3) {
    std::string input = "3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1\n1 3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// N = 6: 1 → 2 → 6 (×3) or 1 → 3 → 6 (×2): both 2 operations
TEST(B1Test, NEquals6) {
    std::string input = "6\n";
    std::string output = run_solution_with_input(solution_main, input);
    // Either sequence is acceptable
    std::string expected1 = "2\n1 2 6";
    std::string expected2 = "2\n1 3 6";
    std::string trimmed_output = trim_copy(output);
    EXPECT_TRUE(trimmed_output == trim_copy(expected1) || trimmed_output == trim_copy(expected2));
}

// N = 10: best is 1→3→9→10 (+2, x3, +1) → 3 ops
TEST(B1Test, NEquals10) {
    std::string input = "10\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3\n1 3 9 10";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Large N: 1000000 (upper bound) — test correctness and speed
TEST(B1Test, LargeN) {
    std::string input = "1000000\n";
    std::string output = run_solution_with_input(solution_main, input);
    // We won't hardcode the full path, but we know min operations is around 20-30
    // Just verify format and that it finishes
    std::istringstream iss(output);
    std::string line1, line2;
    std::getline(iss, line1);
    std::getline(iss, line2);
    EXPECT_FALSE(line1.empty());
    EXPECT_FALSE(line2.empty());
    EXPECT_LE(std::stoi(line1), 30); // Should be <= 30 operations
    EXPECT_EQ(line2.substr(0, 2), "1 "); // Must start with 1
    EXPECT_TRUE(line2.find(" 1000000") != std::string::npos); // Must end with 1000000
}
