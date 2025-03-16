#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(C2_Postman, Example) {
    std::string input = "6\n239 13\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "8510257371";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(C2_Postman, SingleElement) {
    std::string input = "1\n1 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(C2_Postman, TwoElements) {
    std::string input = "2\n1 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    
    // Let's calculate what the correct output should be
    // With a=1, b=1, the sequence is:
    // nextRand24(): cur = 0*1+1 = 1, return 1>>8 = 0
    //              cur = 1*1+1 = 2, return 2>>8 = 0
    //              cur = 2*1+1 = 3, return 3>>8 = 0
    //              cur = 3*1+1 = 4, return 4>>8 = 0
    // So nextRand32() = (0 << 8) ^ 0 = 0
    // Both elements are 0, so the sum of distances is 0
    std::string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(C2_Postman, ThreeElements) {
    std::string input = "3\n1 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    
    // All three elements are 0 (as calculated above)
    // The median is 0, and the sum of distances is 0
    std::string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(C2_Postman, SmokeTest) {
    std::string input = "4\n1 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    
    // All four elements are 0 (as calculated above)
    // The sum of distances is 0
    std::string expected = "0";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}