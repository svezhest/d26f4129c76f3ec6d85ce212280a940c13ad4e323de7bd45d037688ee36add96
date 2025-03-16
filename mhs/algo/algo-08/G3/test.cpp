#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

// Test case: sample input
TEST(G3Test, SampleTestCase) {
    std::string input = "11 6\n"
                  "1 2\n"
                  "1 3\n"
                  "1 4\n"
                  "2 6\n"
                  "2 7\n"
                  "1 5\n"
                  "2 8\n"
                  "4 9\n"
                  "4 10\n"
                  "4 11\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}