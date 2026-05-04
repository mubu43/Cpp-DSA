/*
 * Generate All Permutations
 *
 * Description: Produce every ordering of n distinct integers. There are
 *              n! permutations. The algorithm fixes one position at a time
 *              by swapping each remaining candidate into the current slot,
 *              recursing on the rest, and then swapping back to restore
 *              state for the next iteration.
 * Use cases:   Brute-force search over orderings (Travelling Salesman, n
 *              <= 10), input enumeration for tests, anagram generation.
 * Time complexity: O(n * n!).
 * Space complexity: O(n) recursion + output buffer.
 *
 * Interview notes:
 *  - The "swap, recurse, swap back" pattern is the textbook way to do this
 *    in place. An alternative is to track a `used[]` boolean array.
 *  - With duplicates in the input you would sort first and skip a candidate
 *    if it equals the previous unused one (avoids duplicate permutations).
 */

#include <iostream>

/*
 * printPermutation
 *  Time complexity: O(n).
 */
void printPermutation(int values[], int length) {
    std::cout << "[";
    for (int i = 0; i < length; i = i + 1) {
        std::cout << values[i];
        if (i != length - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "]" << std::endl;
}

/*
 * permuteHelper
 *  Generate all permutations of values[startIndex..length-1] by swapping
 *  each candidate into position `startIndex` and recursing.
 *  Time complexity: O(n * n!).
 */
void permuteHelper(int values[], int length, int startIndex) {
    // Base case: every position is fixed.
    if (startIndex == length) {
        printPermutation(values, length);
        return;
    }

    for (int candidateIndex = startIndex; candidateIndex < length;
         candidateIndex = candidateIndex + 1) {
        // Place candidateIndex's value into position startIndex.
        int temporary = values[startIndex];
        values[startIndex] = values[candidateIndex];
        values[candidateIndex] = temporary;

        // Recurse to fix the remaining positions.
        permuteHelper(values, length, startIndex + 1);

        // Backtrack: restore the array so the next candidate sees the original.
        temporary = values[startIndex];
        values[startIndex] = values[candidateIndex];
        values[candidateIndex] = temporary;
    }
}

/*
 * permute
 *  Public entry point.
 *  Time complexity: O(n * n!).
 */
void permute(int values[], int length) {
    permuteHelper(values, length, 0);
}

// --- DEMO ---
int main() {
    int values[] = {1, 2, 3};
    int length = 3;

    std::cout << "permutations of [1, 2, 3]:" << std::endl;
    permute(values, length);

    return 0;
}
