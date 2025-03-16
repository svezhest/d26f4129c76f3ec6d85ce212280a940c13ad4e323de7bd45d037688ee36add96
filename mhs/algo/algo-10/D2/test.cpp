#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(D2Test, Example1) {
    std::string input = "3\n2 5\n1\n? 2\n- 1\n? 2\n- 2\n? 2\n3 4\n1 1\n- 2\n? 3\n- 3\n? 1\n6 4\n1 2 3 4 5\n- 2\n? 1\n? 2\n? 6\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "-1 1 2\n-1 -1\n-1 2 2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(D2Test, SingleNode) {
    std::string input = "1\n1 2\n- 1\n? 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}