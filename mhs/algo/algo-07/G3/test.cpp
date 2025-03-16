#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(G3Test, SampleTestCase1) {
    std::string input = "3\n1 2 3\n3\n2 1 3\n3\n1 3 5\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(G3Test, SampleTestCase2) {
    std::string input = "3\n1 2 3\n3\n4 5 6\n3\n1 3 5\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// All identical sequences
TEST(G3Test, AllIdentical) {
    std::string input = "3\n1 2 3\n3\n1 2 3\n3\n1 2 3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// One empty sequence
TEST(G3Test, OneEmpty) {
    std::string input = "0\n\n3\n1 2 3\n3\n1 2 3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Two identical, one different
TEST(G3Test, TwoIdenticalOneDifferent) {
    std::string input = "3\n1 2 3\n3\n1 2 3\n3\n4 5 6\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// All have same single element
TEST(G3Test, AllHaveOneCommon) {
    std::string input = "1\n5\n2\n5 1\n3\n5 2 3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Longer common subsequence: 1,3,5
TEST(G3Test, LongerCommon) {
    std::string input = "5\n1 3 5 7 9\n5\n1 2 3 5 8\n5\n1 3 4 5 6\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3"; // 1,3,5
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// No common elements
TEST(G3Test, NoCommonElements) {
    std::string input = "2\n1 2\n2\n3 4\n2\n5 6\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}
