#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(H3_SubmatrixMins, Sample1) {
	std::string in = "1 1\n5\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "5");
}

TEST(H3_SubmatrixMins, Sample2) {
	std::string in = "2 1\n2 1\n3 4\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "2 1\n3 4");
}

TEST(H3_SubmatrixMins, Sample3) {
	std::string in = "2 2\n2 1\n3 4\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "1");
}

TEST(H3_SubmatrixMins, Sample4) {
	std::string in =
		"4 2\n"
		"4 5 3 2\n"
		"1 2 5 4\n"
		"3 4 2 3\n"
		"1 3 5 5\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "1 2 2\n1 2 2\n1 2 2");
}

// Additional tests
TEST(H3_SubmatrixMins, L1Identity) {
	std::string in = "3 1\n9 8 7\n6 5 4\n3 2 1\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "9 8 7\n6 5 4\n3 2 1");
}

TEST(H3_SubmatrixMins, LnWholeMatrixMin) {
	std::string in = "3 3\n9 8 7\n6 5 4\n3 2 1\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "1");
}

TEST(H3_SubmatrixMins, Negatives) {
	std::string in = "3 2\n-1 -2 -3\n-4 -5 -6\n-7 -8 -9\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "-5 -6\n-8 -9");
}

TEST(H3_SubmatrixMins, DuplicatesPlateau) {
	std::string in = "4 3\n1 1 1 2\n1 0 0 2\n1 0 0 2\n2 2 2 2\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "0 0\n0 0");
}

TEST(H3_SubmatrixMins, Mixed) {
	std::string in = "3 2\n5 1 3\n2 4 0\n7 6 8\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "1 0\n2 0");
}

// New corner cases
TEST(H3_SubmatrixMins, AllEqual) {
	std::string in = "4 2\n7 7 7 7\n7 7 7 7\n7 7 7 7\n7 7 7 7\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "7 7 7\n7 7 7\n7 7 7");
}

TEST(H3_SubmatrixMins, CheckerboardExtremes) {
	// 0 and 100 alternate; every 2x2 min should be 0
	std::string in = "4 2\n0 100 0 100\n100 0 100 0\n0 100 0 100\n100 0 100 0\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "0 0 0\n0 0 0\n0 0 0");
}

TEST(H3_SubmatrixMins, IncreasingRowsDecreasingCols) {
	// a[i][j] = i - j
	std::string in = "3 2\n0 -1 -2\n1 0 -1\n2 1 0\n";
	std::string out = run_solution_with_input(solution_main, in);
	// 2x2 mins
	EXPECT_EQ(trim_copy(out), "-1 -2\n0 -1");
}

TEST(H3_SubmatrixMins, LEqualsNminus1) {
	std::string in = "4 3\n9 8 7 6\n5 4 3 2\n1 0 -1 -2\n9 9 9 9\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "-1 -2\n-1 -2");
}

TEST(H3_SubmatrixMins, BoundaryValues) {
	// near limits +/-1e9
	std::string in = "2 2\n1000000000 -1000000000\n-999999999 999999999\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "-1000000000");
}
