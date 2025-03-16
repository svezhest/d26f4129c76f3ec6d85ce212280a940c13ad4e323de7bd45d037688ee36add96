#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(H3Test, SampleTestCase) {
    std::string input = "5\n4 10 0 12 2\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "6";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Base case: 2 nails
// Only one possible connection
TEST(H3Test, TwoNails) {
    std::string input = "2\n1 5\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "4";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Case with 3 nails
// Nails at positions 0, 1, 4
// After sorting: 0, 1, 4
// Distances: 1, 3
// The algorithm: dp1[0]=1, dp0[1]=1, dp1[1]=3+min(INF,1)=4
// Result: 4
TEST(H3Test, ThreeNails) {
    std::string input = "3\n0 4 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "4";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Case with 4 nails
// Nails at positions 0, 2, 5, 9
// After sorting: 0, 2, 5, 9
// Distances: 2, 3, 4
// The algorithm: dp1[0]=2, dp0[1]=2, dp1[1]=3+min(INF,2)=5, dp0[2]=5, dp1[2]=4+min(2,5)=6
// Result: 6
TEST(H3Test, FourNails) {
    std::string input = "4\n0 9 2 5\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "6";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Case where nails are already in a line
// Nails at positions 1, 2, 3, 4, 5, 6
// Distances: 1, 1, 1, 1, 1
// The algorithm: dp1[0]=1, dp0[1]=1, dp1[1]=1+1=2, dp0[2]=2, dp1[2]=1+min(1,2)=2, 
// dp0[3]=2, dp1[3]=1+min(2,2)=3, dp0[4]=3, dp1[4]=1+min(2,3)=3
// Result: 3
TEST(H3Test, NailsInLine) {
    std::string input = "6\n1 2 3 4 5 6\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Case with larger values
// Nails at positions 100, 200, 500, 1000
// After sorting: 100, 200, 500, 1000
// Distances: 100, 300, 500
// The algorithm: dp1[0]=100, dp0[1]=100, dp1[1]=300+min(INF,100)=400, 
// dp0[2]=400, dp1[2]=500+min(100,400)=600
// Result: 600
TEST(H3Test, LargeValues) {
    std::string input = "4\n100 1000 200 500\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "600";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Case with duplicate nail positions
// Nails at positions 1, 1, 3, 3, 5
// After sorting: 1, 1, 3, 3, 5
// Distances: 0, 2, 0, 2
// The algorithm: dp1[0]=0, dp0[1]=0, dp1[1]=2+min(INF,0)=2, 
// dp0[2]=2, dp1[2]=0+min(0,2)=0, dp0[3]=0, dp1[3]=2+min(2,0)=2
// Result: 2
TEST(H3Test, DuplicatePositions) {
    std::string input = "5\n1 1 3 3 5\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}
