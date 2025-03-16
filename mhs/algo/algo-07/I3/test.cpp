#include "test_utils.hpp"
#include <gtest/gtest.h>
#include <sstream>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(I3Test, SampleTestCase) {
    std::string input = "1 7 8 9\n5 2 3 9\n576 8 9 7\n100000 2 3 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    
    // We need to check each line separately since there are multiple test cases
    std::istringstream iss(output);
    std::string line;
    
    std::getline(iss, line);
    EXPECT_EQ(trim_copy(line), "1 1");
    
    std::getline(iss, line);
    EXPECT_EQ(trim_copy(line), "4 1 3 4 5");
    
    std::getline(iss, line);
    EXPECT_EQ(trim_copy(line), "4 1 9 72 576");
    
    // The last line is long, we'll check it starts correctly
    std::getline(iss, line);
    EXPECT_TRUE(line.find("19 1 3 9 18 19") == 0);
}

// n = 1: no operations
TEST(I3Test, NEquals1) {
    std::string input = "1 2 3 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::istringstream iss(output);
    std::string line;
    std::getline(iss, line);
    EXPECT_EQ(trim_copy(line), "1 1");
}

// n = 2: 1→2 via ×2
TEST(I3Test, NEquals2) {
    std::string input = "2 2 3 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::istringstream iss(output);
    std::string line;
    std::getline(iss, line);
    EXPECT_EQ(trim_copy(line), "2 1 2");
}

// n = 4: 1→2→4 via ×2,×2
TEST(I3Test, NEquals4) {
    std::string input = "4 2 3 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::istringstream iss(output);
    std::string line;
    std::getline(iss, line);
    EXPECT_EQ(trim_copy(line), "3 1 2 4");
}

// n = 10, A=2, B=3, C=2: Optimal path has 4 operations (5 numbers)
TEST(I3Test, UsePlusC) {
    std::string input = "10 2 3 2\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::istringstream iss(output);
    std::string line;
    std::getline(iss, line);
    EXPECT_EQ(trim_copy(line), "10, 2, 3, 2, 5");
}

// Large n but power of A: 1→2→4→8→16
TEST(I3Test, PowerOfA) {
    std::string input = "16 2 3 1\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::istringstream iss(output);
    std::string line;
    std::getline(iss, line);
    EXPECT_EQ(trim_copy(line), "5 1 2 4 8 16");
}
