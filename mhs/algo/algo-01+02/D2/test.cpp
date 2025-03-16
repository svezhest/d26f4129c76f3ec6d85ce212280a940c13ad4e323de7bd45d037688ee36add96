#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(D2_ExtraSpaces, Example) {
	std::string out = run_solution_with_input(solution_main, " first    test   \n");
	EXPECT_EQ(trim_copy(out), "first test");
}

TEST(D2_ExtraSpaces, OnlySpaces) {
	std::string out = run_solution_with_input(solution_main, "     \n");
	EXPECT_EQ(trim_copy(out), "");
}

TEST(D2_ExtraSpaces, NoSpaces) {
	std::string out = run_solution_with_input(solution_main, "abc\n");
	EXPECT_EQ(trim_copy(out), "abc");
}

TEST(D2_ExtraSpaces, Mixed) {
	std::string out = run_solution_with_input(solution_main, "  a   b c    d   \n");
	EXPECT_EQ(trim_copy(out), "a b c d");
}

TEST(D2_ExtraSpaces, SingleWordWithPadding) {
	std::string out = run_solution_with_input(solution_main, "   hello   \n");
	EXPECT_EQ(trim_copy(out), "hello");
}

// Additional tests
TEST(D2_ExtraSpaces, EmptyLine) {
	std::string out = run_solution_with_input(solution_main, "\n");
	EXPECT_EQ(trim_copy(out), "");
}

TEST(D2_ExtraSpaces, AlreadyNormalized) {
	std::string out = run_solution_with_input(solution_main, "lorem ipsum dolor sit amet\n");
	EXPECT_EQ(trim_copy(out), "lorem ipsum dolor sit amet");
}

TEST(D2_ExtraSpaces, AlternatingSpaces) {
	std::string out = run_solution_with_input(solution_main, "a  b   c    d\n");
	EXPECT_EQ(trim_copy(out), "a b c d");
}

TEST(D2_ExtraSpaces, NoTrailingNewline) {
	std::string out = run_solution_with_input(solution_main, "  edge   case");
	EXPECT_EQ(trim_copy(out), "edge case");
}

TEST(D2_ExtraSpaces, LongNearLimit) {
	std::string in = std::string("a  a a   a    a a  a   a");
	in.push_back('\n');
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "a a a a a a a a");
}
