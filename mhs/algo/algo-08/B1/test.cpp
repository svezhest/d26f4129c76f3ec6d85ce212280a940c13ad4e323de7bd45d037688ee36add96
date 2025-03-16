#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

// Test case: sample input from problem
TEST(B1Test, SampleTestCase) {
    string input = "5\n"
                  "0 183 163 173 181\n"
                  "183 0 165 172 171\n"
                  "163 165 0 189 302\n"
                  "173 172 189 0 167\n"
                  "181 171 302 167 0\n";
    string output = run_solution_with_input(solution_main, input);
    vector<string> lines = split_lines(output);
    ASSERT_GE(lines.size(), 1);
    string cost = trim_copy(lines[0]);
    EXPECT_EQ(cost, "666");

    // Path must be 5 cities, space separated
    if (lines.size() >= 2) {
        vector<string> path_parts = split_string(trim_copy(lines[1]), ' ');
        EXPECT_EQ(path_parts.size(), 5);
        // We don't enforce exact path, just that it's a permutation
        vector<int> path;
        for (string& s : path_parts) {
            path.push_back(stoi(s));
        }
        sort(path.begin(), path.end());
        for (int i = 0; i < 5; i++) {
            EXPECT_EQ(path[i], i+1);
        }
    }
}