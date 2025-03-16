#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(E2Test, Example) {
    string input = "4 11\n802\n743\n457\n539\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "200";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}
