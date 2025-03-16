#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(B2_SmallFridge, Example120) {
	std::string out = run_solution_with_input(solution_main, "120\n");
	EXPECT_EQ(trim_copy(out), "148 4 5 6");
}

TEST(B2_SmallFridge, Prime13) {
	std::string out = run_solution_with_input(solution_main, "13\n");
	EXPECT_EQ(trim_copy(out), "54 1 1 13");
}

TEST(B2_SmallFridge, Cube1000) {
	std::string out = run_solution_with_input(solution_main, "1000\n");
	EXPECT_EQ(trim_copy(out), "600 10 10 10");
}

TEST(B2_SmallFridge, One) {
	std::string out = run_solution_with_input(solution_main, "1\n");
	EXPECT_EQ(trim_copy(out), "6 1 1 1");
}
