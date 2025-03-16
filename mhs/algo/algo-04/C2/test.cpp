#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(C2_HeapFix, Example1) {
    std::string input = "6\n1 2 3 0 5 6\n";
    std::string output = run_solution_with_input(solution_main, input);
    
    // The output should contain exactly 2 swaps
    std::vector<std::string> lines;
    std::istringstream iss(output);
    std::string line;
    while (std::getline(iss, line)) {
        lines.push_back(line);
    }
    
    EXPECT_EQ(lines.size(), 3); // 1 line for count + 2 lines for swaps
    EXPECT_EQ(lines[0], "2");
    
    // Check that swaps are valid (we can't predict exact order)
    EXPECT_TRUE(lines[1].find("4") != std::string::npos);
    EXPECT_TRUE(lines[2].find("2") != std::string::npos);
}

TEST(C2_HeapFix, Example2) {
    std::string input = "8\n1 9 3 4 5 6 7 8\n";
    std::string output = run_solution_with_input(solution_main, input);
    
    std::vector<std::string> lines;
    std::istringstream iss(output);
    std::string line;
    while (std::getline(iss, line)) {
        lines.push_back(line);
    }
    
    EXPECT_EQ(lines.size(), 3); // 1 line for count + 2 lines for swaps
    EXPECT_EQ(lines[0], "2");
}

TEST(C2_HeapFix, Example3) {
    std::string input = "6\n5 2 3 4 5 0\n";
    std::string output = run_solution_with_input(solution_main, input);
    
    std::vector<std::string> lines;
    std::istringstream iss(output);
    std::string line;
    while (std::getline(iss, line)) {
        lines.push_back(line);
    }
    
    // Just check that we got some swaps (within the limit of 90)
    EXPECT_GE(lines.size(), 1);
    int numSwaps = std::stoi(lines[0]);
    EXPECT_LE(numSwaps, 90);
}

TEST(C2_HeapFix, AlreadyValidHeap) {
    std::string input = "4\n1 2 3 4\n";
    std::string output = run_solution_with_input(solution_main, input);
    
    std::vector<std::string> lines;
    std::istringstream iss(output);
    std::string line;
    while (std::getline(iss, line)) {
        lines.push_back(line);
    }
    
    EXPECT_EQ(lines.size(), 1); // Only count line
    EXPECT_EQ(lines[0], "0");
}

TEST(C2_HeapFix, SingleElement) {
    std::string input = "1\n1\n";
    std::string output = run_solution_with_input(solution_main, input);

    std::vector<std::string> lines;
    std::istringstream iss(output);
    std::string line;
    while (std::getline(iss, line)) {
        lines.push_back(line);
    }

    EXPECT_EQ(lines.size(), 1); // Only count line
    EXPECT_EQ(lines[0], "0");
}

TEST(C2_HeapFix, SmokeTest) {
    std::string input = "3\n1 3 2\n";
    std::string output = run_solution_with_input(solution_main, input);

    std::vector<std::string> lines;
    std::istringstream iss(output);
    std::string line;
    while (std::getline(iss, line)) {
        lines.push_back(line);
    }

    // Should produce a valid heap with minimal swaps
    EXPECT_GE(lines.size(), 1);
    int numSwaps = std::stoi(lines[0]);
    EXPECT_LE(numSwaps, 2); // Should be able to fix with at most 2 swaps
}
