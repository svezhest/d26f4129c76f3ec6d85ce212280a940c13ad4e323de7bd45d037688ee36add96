#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(C1Test, SampleTestCase) {
    std::string input = "7\\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "10";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Base cases
TEST(C1Test, BaseCase1) {
    std::string input = "1\\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

TEST(C1Test, BaseCase2) {
    std::string input = "2\\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "1";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// n = 3: odd → f(2) + f(2) = 1 + 1 = 2
TEST(C1Test, NEquals3) {
    std::string input = "3\\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "2";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// n = 4: even → f(3) + f(1) = 2 + 1 = 3
TEST(C1Test, NEquals4) {
    std::string input = "4\\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "3";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// n = 5: odd → f(4) + f(3) = 3 + 2 = 5
TEST(C1Test, NEquals5) {
    std::string input = "5\\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "5";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// n = 10: even → f(9) + f(7)
// f(9) = f(floor(54/7)=7) + f(6) = f(7)=10 + f(6)=f(5)+f(3)=5+2=7 → 17
// f(7)=10 → f(10)=17+10=27
TEST(C1Test, NEquals10) {
    std::string input = "10\\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::string expected = "27";
    EXPECT_EQ(trim_copy(output), trim_copy(expected));
}

// Very large n — just test it runs without stack overflow (assumes memoization)
TEST(C1Test, LargeN) {
    std::string input = "1000000000000\\n";  // 1e12
    std::string output = run_solution_with_input(solution_main, input);
    // We don't know exact value, but it should be fast and not crash
    EXPECT_FALSE(trim_copy(output).empty());
    // Value should be positive and mod 2^32
    uint64_t result = std::stoull(trim_copy(output));
    EXPECT_LT(result, 4294967296ULL);  // 2^32
}
