#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(F2Test, Example) {
    string input = "1 +\n1 +\n1 +\n2 . 2\n2 . 3\n3 . 30000\n601 . 1\n601 . "
                   "2\n602 . 3\n602 +\n602 +\n1202 . 2\n";
    string output = run_solution_with_input(solution_main, input);
    string expected = "1\n2\n3\n+\n+\n-\n-\n+\n-\n1\n3\n-";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}