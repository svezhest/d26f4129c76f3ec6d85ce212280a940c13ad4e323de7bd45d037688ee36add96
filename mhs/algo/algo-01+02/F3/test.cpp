#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(F3_Queue, Example) {
	std::string in =
		"9\n"
		"2 10 1\n"
		"2 20 1\n"
		"1 30 1\n"
		"2 40 2\n"
		"1 50 2\n"
		"1 60 1\n"
		"1 70 3\n"
		"2 80 3\n"
		"2 90 1\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "20 40 20 0 -1");
}

TEST(F3_Queue, ImmediateServe) {
	std::string in =
		"3\n"
		"1 5 2\n"
		"2 5 2\n"
		"2 10 2\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "0 -1");
}

TEST(F3_Queue, ServeDifferentItems) {
	std::string in =
		"6\n"
		"2 1 1\n"
		"2 2 2\n"
		"1 3 2\n"
		"1 4 1\n"
		"2 5 2\n"
		"1 6 2\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "3 2 1");
}

// New tests
TEST(F3_Queue, StockBeforePeople_AllZeroWait) {
	std::string in =
		"5\n"
		"1 1 1\n"
		"1 1 2\n"
		"2 2 1\n"
		"2 3 2\n"
		"2 4 1\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "0 0 -1");
}

TEST(F3_Queue, SameTimeArrivalThenStock) {
	// Two people arrive at T=10 wanting item 5, stock arrives also at T=10 after them
	std::string in =
		"3\n"
		"2 10 5\n"
		"2 10 5\n"
		"1 10 5\n";
	std::string out = run_solution_with_input(solution_main, in);
	// Only one unit stocked, first waits 0, second remains -1
	EXPECT_EQ(trim_copy(out), "0 -1");
}

TEST(F3_Queue, StockOtherItems_NoService) {
	std::string in =
		"4\n"
		"2 1 3\n"
		"1 2 1\n"
		"1 3 2\n"
		"1 4 4\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "-1");
}

TEST(F3_Queue, ServeManyFromQueue) {
	std::string in =
		"6\n"
		"2 5 7\n"
		"2 6 7\n"
		"2 7 7\n"
		"1 8 7\n"
		"1 9 7\n"
		"1 10 7\n";
	std::string out = run_solution_with_input(solution_main, in);
	// waits: (8-5)=3, (9-6)=3, (10-7)=3
	EXPECT_EQ(trim_copy(out), "3 3 3");
}

TEST(F3_Queue, BlockingByFront) {
	// First wants item 1, second wants 2; stock for 2 arrives first but cannot serve second due to blocking
	std::string in =
		"5\n"
		"2 10 1\n"
		"2 11 2\n"
		"1 12 2\n"
		"1 13 1\n"
		"1 14 2\n";
	std::string out = run_solution_with_input(solution_main, in);
	// Serves first at T=13 => wait 3; then serves second at T=13 as stock 2 was available since T=12 => wait 2
	EXPECT_EQ(trim_copy(out), "3 2");
}

TEST(F3_Queue, MultipleStockSameTime) {
	// Two stocks at same time should serve two queued people; later arrival not served without new stock
	std::string in =
		"5\n"
		"2 5 9\n"
		"2 6 9\n"
		"1 10 9\n"
		"1 10 9\n"
		"2 20 9\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "5 4 -1");
}

TEST(F3_Queue, LongQueueNoService) {
	std::string in =
		"5\n"
		"2 1 3\n"
		"2 2 3\n"
		"2 3 3\n"
		"2 4 3\n"
		"2 5 3\n";
	std::string out = run_solution_with_input(solution_main, in);
	EXPECT_EQ(trim_copy(out), "-1 -1 -1 -1 -1");
}
