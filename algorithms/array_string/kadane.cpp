/*
 * Kadane's Algorithm (Maximum Subarray Sum)
 *
 * Description: Find the contiguous subarray with the largest sum in a
 *              one-dimensional array of integers (possibly negative).
 *              Walk the array keeping two running values:
 *                bestEndingHere - best sum of any subarray ending at i
 *                bestSoFar      - best sum seen anywhere
 *              At each step, bestEndingHere = max(values[i],
 *                                                bestEndingHere + values[i]).
 * Use cases:   Stock-profit-like problems, signal processing, any "best
 *              contiguous block" question.
 * Time complexity: O(n).
 * Space complexity: O(1).
 *
 * Interview notes:
 *  - Watch out for arrays of all-negative numbers. The version below
 *    correctly returns the *least negative* element (the largest single
 *    value), which is the standard expected behavior.
 *  - Variants ask for the start/end indices, not just the sum; track the
 *    indices alongside the running sums.
 */

#include <iostream>

/*
 * maxSubarraySum
 *  Return the maximum sum of any non-empty contiguous subarray.
 *  Time complexity: O(n).
 */
int maxSubarraySum(int values[], int length) {
    // Initialize both with the first element so the result is well-defined
    // even when every value is negative.
    int bestEndingHere = values[0];
    int bestSoFar = values[0];

    for (int i = 1; i < length; i = i + 1) {
        // Either extend the previous subarray or start a new one at values[i].
        int extended = bestEndingHere + values[i];
        if (values[i] > extended) {
            bestEndingHere = values[i];
        } else {
            bestEndingHere = extended;
        }
        if (bestEndingHere > bestSoFar) {
            bestSoFar = bestEndingHere;
        }
    }
    return bestSoFar;
}

// --- DEMO ---
int main() {
    int values1[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    std::cout << "maxSubarraySum (mixed) = "
              << maxSubarraySum(values1, 9) << std::endl;
    std::cout << "(expected 6, from [4, -1, 2, 1])" << std::endl;

    int values2[] = {-3, -1, -7, -2};
    std::cout << "maxSubarraySum (all-negative) = "
              << maxSubarraySum(values2, 4) << std::endl;
    std::cout << "(expected -1)" << std::endl;

    return 0;
}
