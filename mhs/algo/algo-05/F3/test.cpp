#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(F3_ClosestPoint, Example) {
    std::string input = "5\n3 2\n-1 10\n2 4\n5 -2\n5 -2\n4\n-3 7\n6 5\n5 -3\n2 -1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "-1 10\n2 4\n5 -2\n3 2\n";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(F3_ClosestPoint, SinglePoint) {
    std::string input = "1\n5 7\n3\n1 1\n2 2\n3 3\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "5 7\n5 7\n5 7\n";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(F3_ClosestPoint, AllPointsSame) {
    std::string input = "3\n2 3\n2 3\n2 3\n2\n1 1\n4 4\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2 3\n2 3\n";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(F3_ClosestPoint, TwoPointsHorizontal) {
    std::string input = "2\n0 0\n4 0\n3\n2 1\n2 -1\n2 0\n";
    std::string output = run_solution_with_input(solution_main, input);
    // For (2,1) and (2,-1), both points are equally distant
    // (0,0) is lexicographically smaller than (4,0)
    // For (2,0), both points are equally distant (distance = 2)
    // (0,0) is lexicographically smaller than (4,0)
    std::string expected = "0 0\n0 0\n0 0\n";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(F3_ClosestPoint, VerticalLine) {
    std::string input = "3\n1 1\n1 3\n1 5\n2\n1 2\n1 4\n";
    std::string output = run_solution_with_input(solution_main, input);
    // For (1,2), distance to (1,1) is 1, to (1,3) is 1
    // (1,1) is lexicographically smaller than (1,3)
    // For (1,4), distance to (1,3) is 1, to (1,5) is 1
    // (1,3) is lexicographically smaller than (1,5)
    std::string expected = "1 1\n1 3\n";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(F3_ClosestPoint, SmokeTest) {
    std::string input = "4\n0 0\n1 1\n2 2\n3 3\n1\n1 2\n";
    std::string output = run_solution_with_input(solution_main, input);
    // Point (1,2) is closest to (1,1) or (2,2)
    // Distance to (1,1) is sqrt(1) = 1
    // Distance to (2,2) is sqrt(1) = 1
    // (1,1) is lexicographically smaller than (2,2)
    std::string expected = "1 1\n";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}