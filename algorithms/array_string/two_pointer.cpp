/*
 * Two-Pointer Technique
 *
 * Description: Use two indices that move through the array together (or
 *              from opposite ends) to solve a problem in O(n) instead of
 *              O(n^2). Classic example: given a sorted array, find a pair
 *              that sums to a target. Move the left pointer right when the
 *              sum is too small, the right pointer left when it is too big.
 * Use cases:   Pair-sum on sorted arrays, removing duplicates from a sorted
 *              array, palindrome checks, partition / Dutch flag problems,
 *              merging two sorted arrays.
 * Time complexity: O(n).
 * Space complexity: O(1).
 *
 * Interview notes:
 *  - The "sorted" precondition is what unlocks the technique. On unsorted
 *    data you usually need a hash map instead (still O(n) but O(n) space).
 *  - Be deliberate about whether your two pointers are inclusive bounds or
 *    half-open: off-by-one errors lurk everywhere.
 */

#include <iostream>

/*
 * pairSumSorted
 *  Search a *sorted* array for a pair (i, j) with i < j whose values sum
 *  to `target`. Writes the indices to outFirst / outSecond and returns
 *  true if such a pair exists.
 *  Time complexity: O(n).
 */
bool pairSumSorted(int values[], int length, int target,
                   int& outFirst, int& outSecond) {
    int leftIndex = 0;
    int rightIndex = length - 1;

    while (leftIndex < rightIndex) {
        int sum = values[leftIndex] + values[rightIndex];
        if (sum == target) {
            outFirst = leftIndex;
            outSecond = rightIndex;
            return true;
        }
        if (sum < target) {
            // Need a larger sum; advance the left (smaller-valued) pointer.
            leftIndex = leftIndex + 1;
        } else {
            // Need a smaller sum; retreat the right pointer.
            rightIndex = rightIndex - 1;
        }
    }
    return false;
}

// --- DEMO ---
int main() {
    int values[] = {1, 2, 4, 7, 11, 15};
    int length = 6;
    int targets[] = {9, 22, 100};

    for (int i = 0; i < 3; i = i + 1) {
        int firstIndex = -1;
        int secondIndex = -1;
        bool found = pairSumSorted(values, length, targets[i], firstIndex, secondIndex);

        std::cout << "target " << targets[i] << ": ";
        if (found) {
            std::cout << "indices (" << firstIndex << ", " << secondIndex << ")"
                      << " values (" << values[firstIndex] << ", "
                      << values[secondIndex] << ")" << std::endl;
        } else {
            std::cout << "no pair" << std::endl;
        }
    }

    return 0;
}
