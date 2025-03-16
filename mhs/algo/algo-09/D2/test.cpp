#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

// Existing tests

TEST(D2Test, Example1) {
    string input = "3\n3 9 5\n2 1 3\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(D2Test, Example2) {
    string input = "3\n5 4 5\n14 14 14\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(D2Test, Example3) {
    string input = "7\n1 5 5 1 3 4 1\n6 7 6 6 11 7 4\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "5";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// New tests

// Single candy: can take it
TEST(D2Test, SingleCandy_Take) {
    string input = "1\n2\n5\n"; // a=2, c=5 → 2 <= 5
    string output = run_solution_with_input(solution_main, input);
    string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Single candy: cannot take it
TEST(D2Test, SingleCandy_CannotTake) {
    string input = "1\n7\n5\n"; // a=7 > c=5
    string output = run_solution_with_input(solution_main, input);
    string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// All candies can be taken
TEST(D2Test, AllCanBeTaken) {
    string input = "3\n1 2 3\n10 10 10\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// None can be taken
TEST(D2Test, NoneCanBeTaken) {
    string input = "2\n5 6\n4 5\n"; // both a_i > c_i
    string output = run_solution_with_input(solution_main, input);
    string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Equal a_i, different c_i — should sort by c_i ascending
TEST(D2Test, EqualA_DifferentC) {
    string input = "3\n3 3 3\n2 5 4\n"; // only one can be taken: the one with c=5 or c=4?
    // Sorted by c: [2,5,4] → order: c=2, c=4, c=5
    // Take c=2: cur=3 > 2 → remove → count=0
    // Then c=4: cur=3 <=4 → take → count=1
    // Then c=5: cur=6 >5 → remove largest (3) → cur=3 → count=1
    // Final count = 1
    string output = run_solution_with_input(solution_main, input);
    string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Large values
TEST(D2Test, LargeValues) {
    string input = "2\n1000000 1\n1000000 2\n";
    // First: a=1000000, c=1000000 → cur=1000000 <= c → ok
    // Second: a=1, c=2 → cur=1000001 > 2 → remove largest (1000000) → cur=1 → count=1
    string output = run_solution_with_input(solution_main, input);
    string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}