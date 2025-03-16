#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

TEST(D2_Donuts, Example1) {
    std::string input = "4 90\n1 2 10 50\n";
    std::string output = run_solution_with_input(solution_main, input);
    
    std::vector<std::string> lines;
    std::istringstream iss(output);
    std::string line;
    while (std::getline(iss, line)) {
        lines.push_back(line);
    }
    
    EXPECT_EQ(lines.size(), 2);
    EXPECT_EQ(lines[0], "5");
    
    // Check that the coins sum to 90
    std::istringstream coins_stream(lines[1]);
    int sum = 0;
    int coin;
    while (coins_stream >> coin) {
        sum += coin;
    }
    EXPECT_EQ(sum, 90);
}

TEST(D2_Donuts, Example2) {
    std::string input = "4 3\n1 2 10 50\n";
    std::string output = run_solution_with_input(solution_main, input);
    
    std::vector<std::string> lines;
    std::istringstream iss(output);
    std::string line;
    while (std::getline(iss, line)) {
        lines.push_back(line);
    }
    
    EXPECT_EQ(lines.size(), 2);
    EXPECT_EQ(lines[0], "2");
    
    // Check that the coins sum to 3
    std::istringstream coins_stream(lines[1]);
    int sum = 0;
    int coin;
    while (coins_stream >> coin) {
        sum += coin;
    }
    EXPECT_EQ(sum, 3);
}

TEST(D2_Donuts, SingleCoin) {
    std::string input = "1 5\n1\n";
    std::string output = run_solution_with_input(solution_main, input);
    
    std::vector<std::string> lines;
    std::istringstream iss(output);
    std::string line;
    while (std::getline(iss, line)) {
        lines.push_back(line);
    }
    
    EXPECT_EQ(lines.size(), 2);
    EXPECT_EQ(lines[0], "5");
    EXPECT_EQ(lines[1], "1 1 1 1 1");
}

TEST(D2_Donuts, PerfectFit) {
    std::string input = "3 10\n1 2 5\n";
    std::string output = run_solution_with_input(solution_main, input);
    
    std::vector<std::string> lines;
    std::istringstream iss(output);
    std::string line;
    while (std::getline(iss, line)) {
        lines.push_back(line);
    }
    
    EXPECT_EQ(lines.size(), 2);
    EXPECT_EQ(lines[0], "2");
    
    // Should use 5 + 5 = 10
    std::istringstream coins_stream(lines[1]);
    int sum = 0;
    int coin;
    while (coins_stream >> coin) {
        sum += coin;
    }
    EXPECT_EQ(sum, 10);
}

TEST(D2_Donuts, LargeAmount) {
    std::string input = "2 100\n1 10\n";
    std::string output = run_solution_with_input(solution_main, input);

    std::vector<std::string> lines;
    std::istringstream iss(output);
    std::string line;
    while (std::getline(iss, line)) {
        lines.push_back(line);
    }

    EXPECT_EQ(lines.size(), 2);
    EXPECT_EQ(lines[0], "10"); // 10 coins of value 10

    // Check that the coins sum to 100
    std::istringstream coins_stream(lines[1]);
    int sum = 0;
    int coin;
    while (coins_stream >> coin) {
        sum += coin;
    }
    EXPECT_EQ(sum, 100);
}

TEST(D2_Donuts, SmokeTest) {
    std::string input = "2 5\n1 2\n";
    std::string output = run_solution_with_input(solution_main, input);

    std::vector<std::string> lines;
    std::istringstream iss(output);
    std::string line;
    while (std::getline(iss, line)) {
        lines.push_back(line);
    }

    EXPECT_EQ(lines.size(), 2);
    EXPECT_EQ(lines[0], "3"); // Should use 2+2+1 = 5
}
