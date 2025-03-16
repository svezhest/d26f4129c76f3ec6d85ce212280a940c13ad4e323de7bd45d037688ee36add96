#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(B1Test, Example1) {
    std::string input = "3 10.0\n4.5 5.0\n8.0 9.0\n4.5 4.1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "9.100000000";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(B1Test, Example2) {
    std::string input = "5 20.00\n7.08 8.18\n1.27 4.46\n2.28 4.53\n8.02 9.69\n8.77 4.68\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "26.860000000";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}