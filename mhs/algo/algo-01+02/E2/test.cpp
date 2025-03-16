#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(E2_RPN, Example) {
	std::string out = run_solution_with_input(solution_main, "8 9 + 1 7 - *\n");
	EXPECT_EQ(trim_copy(out), "-102");
}

TEST(E2_RPN, SimpleAddMul) {
	std::string out = run_solution_with_input(solution_main, "2 3 + 4 *\n");
	EXPECT_EQ(trim_copy(out), "20");
}

TEST(E2_RPN, SubtractionOrder) {
	std::string out = run_solution_with_input(solution_main, "9 2 - 3 *\n");
	EXPECT_EQ(trim_copy(out), "21");
}

TEST(E2_RPN, Chain) {
	std::string out = run_solution_with_input(solution_main, "1 2 + 3 + 4 + 5 +\n");
	EXPECT_EQ(trim_copy(out), "15");
}

// Additional tests
TEST(E2_RPN, WithExtraSpaces) {
	std::string out = run_solution_with_input(solution_main, "  3   4   *   2   +   \n");
	EXPECT_EQ(trim_copy(out), "14");
}

TEST(E2_RPN, Zeros) {
	std::string out = run_solution_with_input(solution_main, "0 0 + 0 *\n");
	EXPECT_EQ(trim_copy(out), "0");
}

TEST(E2_RPN, NestedOps) {
	// (1+(2*3))*(4-2) => 7*2=14
	std::string out = run_solution_with_input(solution_main, "1 2 3 * + 4 2 - *\n");
	EXPECT_EQ(trim_copy(out), "14");
}

TEST(E2_RPN, LongChain) {
	// (((((1+1)+1)+1)+1)+1) = 6
	std::string out = run_solution_with_input(solution_main, "1 1 + 1 + 1 + 1 + 1 +\n");
	EXPECT_EQ(trim_copy(out), "6");
}

TEST(E2_RPN, NegativeResult) {
	std::string out = run_solution_with_input(solution_main, "2 9 -\n");
	EXPECT_EQ(trim_copy(out), "-7");
}
