#include "test_utils.hpp"
#include <gtest/gtest.h>

#define main solution_main
#include "solution.cpp"
#undef main

// Test case: sample input
TEST(H3Test, SampleTestCase) {
    std::string input = "4 3\n1 2 3 6\n";
    std::string output = run_solution_with_input(solution_main, input);
    std::vector<std::string> lines = split_lines(output);
    ASSERT_GE(lines.size(), 2);
    double std_dev = stod(trim_copy(lines[0]));
    // Expected: sqrt(( (2-4)^2 + (3-4)^2 + (6-4)^2 )/3) = sqrt((4+1+4)/3)=sqrt(3)≈1.732
    // But sample output is 1.41421356237309514547
    // Let me recalc: 
    // Assignment: 1->1, 1->1, 2->2, 3->3 → sums: 1+2=3, 3, 6 → mean=4
    // variance = ((3-4)^2 + (3-4)^2 + (6-4)^2)/3 = (1+1+4)/3 = 6/3=2 → std=sqrt(2)≈1.414 ✓
    EXPECT_NEAR(std_dev, sqrt(2), 1e-5);

    // Check assignment
    std::vector<std::string> assignment = split_string(trim_copy(lines[1]), ' ');
    ASSERT_EQ(assignment.size(), 4);
    // We don't enforce exact assignment, but it should be valid
    for (std::string& s : assignment) {
        int g = stoi(s);
        EXPECT_GE(g, 1);
        EXPECT_LE(g, 3);
    }
}