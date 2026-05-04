/*
 * Sliding Window Technique
 *
 * Description: Maintain a contiguous "window" [left, right] that grows or
 *              shrinks as you walk through the array, keeping a running
 *              statistic (sum, count, max...) updated incrementally rather
 *              than recomputed from scratch.
 * Use cases:   Maximum sum of a fixed-size subarray, longest substring
 *              without repeating characters, smallest subarray with sum >=
 *              S, frequency-count problems.
 * Time complexity: O(n) (each index enters and leaves the window once).
 * Space complexity: O(1) extra for fixed-window or O(k) for variable
 *                   windows that store frequency tables.
 *
 * Interview notes:
 *  - Two flavors: fixed-size (right - left + 1 = k) and variable-size
 *    (window grows/shrinks based on a constraint). Be sure which one the
 *    problem wants.
 *  - "Update incrementally" is the whole point: subtract the element that
 *    leaves and add the one that enters in O(1).
 */

#include <iostream>

/*
 * maxSumOfWindow
 *  Return the maximum sum of any contiguous subarray of size `windowSize`.
 *  Returns -1 when the input is too short.
 *  Time complexity: O(n).
 */
int maxSumOfWindow(int values[], int length, int windowSize) {
    if (length < windowSize) {
        return -1;
    }

    // Compute the sum of the very first window from scratch.
    int currentSum = 0;
    for (int i = 0; i < windowSize; i = i + 1) {
        currentSum = currentSum + values[i];
    }
    int bestSum = currentSum;

    // Slide the window forward one slot at a time, updating the sum
    // by adding the new rightmost element and subtracting the one that left.
    for (int rightIndex = windowSize; rightIndex < length; rightIndex = rightIndex + 1) {
        int leftIndex = rightIndex - windowSize;
        currentSum = currentSum + values[rightIndex] - values[leftIndex];
        if (currentSum > bestSum) {
            bestSum = currentSum;
        }
    }
    return bestSum;
}

// --- DEMO ---
int main() {
    int values[] = {2, 1, 5, 1, 3, 2};
    int length = 6;
    int windowSize = 3;

    std::cout << "maxSumOfWindow(size=3) = "
              << maxSumOfWindow(values, length, windowSize) << std::endl;
    std::cout << "(expected 9, from subarray [5, 1, 3])" << std::endl;

    std::cout << "maxSumOfWindow(size=2) = "
              << maxSumOfWindow(values, length, 2) << std::endl;

    return 0;
}
