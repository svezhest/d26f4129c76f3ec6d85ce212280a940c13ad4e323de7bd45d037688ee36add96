#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(A1_SpriteCooler, Case12) {
	std::string output = run_solution_with_input(solution_main, "12\n");
	EXPECT_EQ(trim_copy(output), "2 2 3");
}

TEST(A1_SpriteCooler, Case13) {
	std::string output = run_solution_with_input(solution_main, "13\n");
	EXPECT_EQ(trim_copy(output), "1 1 13");
}

TEST(A1_SpriteCooler, Case1e6) {
	std::string output = run_solution_with_input(solution_main, "1000000\n");
	EXPECT_EQ(trim_copy(output), "100 100 100");
}

// Additional coverage
TEST(A1_SpriteCooler, Case1) {
	std::string output = run_solution_with_input(solution_main, "1\n");
	EXPECT_EQ(trim_copy(output), "1 1 1");
}

TEST(A1_SpriteCooler, Case2) {
	std::string output = run_solution_with_input(solution_main, "2\n");
	EXPECT_EQ(trim_copy(output), "1 1 2");
}

TEST(A1_SpriteCooler, Case3) {
	std::string output = run_solution_with_input(solution_main, "3\n");
	EXPECT_EQ(trim_copy(output), "1 1 3");
}

TEST(A1_SpriteCooler, Case4) {
	std::string output = run_solution_with_input(solution_main, "4\n");
	EXPECT_EQ(trim_copy(output), "1 2 2");
}

TEST(A1_SpriteCooler, Case8) {
	std::string output = run_solution_with_input(solution_main, "8\n");
	EXPECT_EQ(trim_copy(output), "2 2 2");
}

TEST(A1_SpriteCooler, Case27) {
	std::string output = run_solution_with_input(solution_main, "27\n");
	EXPECT_EQ(trim_copy(output), "3 3 3");
}

TEST(A1_SpriteCooler, Case36) {
	std::string output = run_solution_with_input(solution_main, "36\n");
	EXPECT_EQ(trim_copy(output), "3 3 4");
}

TEST(A1_SpriteCooler, Case48) {
	std::string output = run_solution_with_input(solution_main, "48\n");
	EXPECT_EQ(trim_copy(output), "3 4 4");
}
