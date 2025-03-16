#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(C1_RectIntersectionArea, Example) {
	std::string out = run_solution_with_input(solution_main, "2\n0 0 2 2\n1 1 3 3\n");
	EXPECT_EQ(trim_copy(out), "1");
}

TEST(C1_RectIntersectionArea, NoOverlap) {
	std::string out = run_solution_with_input(solution_main, "2\n0 0 1 1\n2 2 3 3\n");
	EXPECT_EQ(trim_copy(out), "0");
}

TEST(C1_RectIntersectionArea, FullOverlap) {
	std::string out = run_solution_with_input(solution_main, "2\n0 0 5 5\n1 1 4 4\n");
	EXPECT_EQ(trim_copy(out), "9");
}

TEST(C1_RectIntersectionArea, DegenerateToLine) {
	std::string out = run_solution_with_input(solution_main, "2\n0 0 2 0\n1 -1 3 1\n");
	EXPECT_EQ(trim_copy(out), "0");
}

TEST(C1_RectIntersectionArea, ManyRectangles) {
	std::string out = run_solution_with_input(solution_main,
		"4\n0 0 10 10\n2 2 8 8\n3 1 9 9\n4 4 7 7\n");
	EXPECT_EQ(trim_copy(out), "9");
}

TEST(C1_RectIntersectionArea, TouchingEdgesNoArea) {
	std::string out = run_solution_with_input(solution_main, "2\n0 0 1 1\n1 0 2 1\n");
	EXPECT_EQ(trim_copy(out), "0");
}

TEST(C1_RectIntersectionArea, NegativeCoordinates) {
	std::string out = run_solution_with_input(solution_main, "2\n-5 -5 -1 -1\n-3 -4 0 0\n");
	// Intersection: [-3,-4] to [-1,-1] => width=2, height=3 => 6
	EXPECT_EQ(trim_copy(out), "6");
}

TEST(C1_RectIntersectionArea, PointIntersection) {
	std::string out = run_solution_with_input(solution_main, "2\n0 0 1 1\n1 1 2 2\n");
	EXPECT_EQ(trim_copy(out), "0");
}

TEST(C1_RectIntersectionArea, LargeValues) {
	std::string out = run_solution_with_input(solution_main, "2\n0 0 1000000000 1000000000\n1 2 999999999 999999998\n");
	// width=999999999-1=999999998, height=999999998-2=999999996 => product fits in 128 bits but OK as text compare
	EXPECT_EQ(trim_copy(out), "999999994000000008");
}
