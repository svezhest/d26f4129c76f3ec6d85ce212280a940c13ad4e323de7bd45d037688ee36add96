#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(G3_TiredProfessor, Sample1) {
	std::string in = "4 1\n1 2 3 4\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "2 3 4 5");
}

TEST(G3_TiredProfessor, Sample2) {
	std::string in = "4 1000\n1 2 3 4\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "1062488873 1072033429 1060433235 57573251");
}

TEST(G3_TiredProfessor, Sample3) {
	std::string in = "4 1\n4 3 2 1\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "1073741821 4 3 2");
}

TEST(G3_TiredProfessor, Sample4) {
	std::string in = "4 2\n4 3 2 1\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "5 1073741821 4 3");
}

// Additional tests
TEST(G3_TiredProfessor, SingleElement) {
	// With n=1, each step does RHS branch (x>=y), value becomes (y-x) mod 2^30 = 0
	std::string in = "1 5\n123\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "0");
}

TEST(G3_TiredProfessor, EqualEnds) {
	// Start with equal ends => goes to else-branch
	std::string in = "3 1\n7 8 7\n";
	std::string out = run_solution_with_input(solution_main, in);
	// x=7,y=7 -> write (y-x)=0 on left, erase right: 0 7 8
	EXPECT_EQ(trim_copy(out), "0 7 8");
}

TEST(G3_TiredProfessor, SmallKManualCheck) {
	// n=3, k=3; simulate by hand a few steps
	std::string in = "3 3\n1 1 2\n";
	std::string out = run_solution_with_input(solution_main, in);
	// Step1: x=1<y=2 -> erase left, push (1+2)=3 => 1 2 3
	// Step2: x=1<y=3 -> -> 2 3 4
	// Step3: x=2<y=4 -> -> 3 4 6
	EXPECT_EQ(trim_copy(out), "3 4 6");
}

TEST(G3_TiredProfessor, LargeValuesMasking) {
	// Values reduced mod 2^30
	std::string in = "2 1\n1073741824 1073741824\n"; // 2^30 each, masked to 0 0
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "0 0");
}
