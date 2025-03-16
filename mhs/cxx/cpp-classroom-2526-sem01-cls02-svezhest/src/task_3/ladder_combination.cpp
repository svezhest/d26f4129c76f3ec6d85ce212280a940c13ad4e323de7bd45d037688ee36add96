#include "ladder_combination.hpp"

uint64_t ladderCombinations(uint8_t steps) {
    static uint64_t combinations[255] = {};
    static uint8_t max_computed = 0;
    
    if (steps > max_computed) {
        if (max_computed == 0) {
            combinations[0] = 0;
            combinations[1] = 1;
            combinations[2] = 1;
            max_computed = 2;
        }

        for (uint16_t i = static_cast<uint16_t>(max_computed) + 1; i <= steps; ++i) {
            combinations[i] = combinations[i-1] + combinations[i-2];
        }
        max_computed = steps;
    }
    
    return combinations[steps];
}
