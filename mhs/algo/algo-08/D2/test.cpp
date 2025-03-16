#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(D2Test, SampleTestCase) {
    std::string input = "4\n"
                   "10\n"
                   "11\n"
                   "12\n"
                   "13\n"
                   "3\n"
                   "17 2 1 3\n"
                   "25 3 2 3 4\n"
                   "15 2 3 4\n"
                   "3 1 3 4\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "25";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(D2Test, OnlyIndividual) {
    std::string input = "2\n10\n20\n0\n2 1 2\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "30";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}