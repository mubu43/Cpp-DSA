/*
 * Generate All Subsets (Power Set)
 *
 * Description: Given an array of n distinct integers, generate every
 *              subset (including the empty set and the full set). There
 *              are 2^n subsets. Two standard approaches:
 *                1. Backtracking: for each element, choose to include it
 *                   or skip it.
 *                2. Bitmask: enumerate every integer from 0 to (2^n - 1);
 *                   each bit pattern selects which elements to include.
 *              This file shows both for completeness.
 * Use cases:   Search-space enumeration, subset-sum brute force, generating
 *              feature combinations, problem statements with N <= ~20.
 * Time complexity: O(n * 2^n) (we touch n elements per subset).
 * Space complexity: O(n) for recursion + buffer in the backtracking version.
 *
 * Interview notes:
 *  - Bitmask version is shorter and avoids recursion but only works for
 *    small n (n <= 30 or so). Backtracking generalizes more naturally to
 *    constrained variants ("subsets that sum to k", etc.).
 *  - Be precise about ordering: the two approaches produce subsets in
 *    different orders.
 */

#include <iostream>

const int MAX_N = 16;

// Buffer used by the backtracking version.
static int chosenValues[MAX_N];

/*
 * printSubset
 *  Time complexity: O(k) where k is the subset size.
 */
void printSubset(int subset[], int size) {
    std::cout << "{";
    for (int i = 0; i < size; i = i + 1) {
        std::cout << subset[i];
        if (i != size - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "}" << std::endl;
}

/*
 * subsetsBacktracking
 *  Recursive include / exclude exploration.
 *  Time complexity: O(n * 2^n).
 */
void subsetsBacktracking(int values[], int length, int currentIndex, int chosenCount) {
    // Base case: decided every element; print the current subset.
    if (currentIndex == length) {
        printSubset(chosenValues, chosenCount);
        return;
    }

    // Choice 1: skip values[currentIndex].
    subsetsBacktracking(values, length, currentIndex + 1, chosenCount);

    // Choice 2: include values[currentIndex] and recurse.
    chosenValues[chosenCount] = values[currentIndex];
    subsetsBacktracking(values, length, currentIndex + 1, chosenCount + 1);
}

/*
 * subsetsBitmask
 *  Iterate through all 2^n bitmasks; bit k of the mask means "include element k".
 *  Time complexity: O(n * 2^n).
 */
void subsetsBitmask(int values[], int length) {
    int totalMasks = 1 << length;     // 2^length
    int subsetBuffer[MAX_N];

    for (int mask = 0; mask < totalMasks; mask = mask + 1) {
        int subsetSize = 0;
        // Inspect each bit; if it is set, include the corresponding element.
        for (int bit = 0; bit < length; bit = bit + 1) {
            if ((mask >> bit) & 1) {
                subsetBuffer[subsetSize] = values[bit];
                subsetSize = subsetSize + 1;
            }
        }
        printSubset(subsetBuffer, subsetSize);
    }
}

// --- DEMO ---
int main() {
    int values[] = {1, 2, 3};
    int length = 3;

    std::cout << "subsets via backtracking:" << std::endl;
    subsetsBacktracking(values, length, 0, 0);

    std::cout << std::endl << "subsets via bitmask:" << std::endl;
    subsetsBitmask(values, length);

    return 0;
}
