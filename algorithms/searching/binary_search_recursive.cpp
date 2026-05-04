/*
 * Binary Search (recursive)
 *
 * Description: Same idea as iterative binary search, but the half that
 *              still might contain the target is examined by a recursive
 *              call instead of a loop.
 * Use cases:   Pedagogical clarity; converting between recursive and
 *              iterative formulations is a common interview warm-up.
 * Time complexity: O(log n).
 * Space complexity: O(log n) due to the recursion stack.
 *
 * Interview notes:
 *  - Same correctness gotchas as the iterative version: midpoint overflow
 *    and the boundary conditions.
 *  - Tail-call optimization can collapse this back into the iterative
 *    version; do not rely on it in C++.
 */

#include <iostream>

/*
 * binarySearchRecursive
 *  Recursively search values[low..high] for `target`.
 *  Returns: the index of `target`, or -1 if not present.
 *  Time complexity: O(log n).
 */
int binarySearchRecursive(int values[], int low, int high, int target) {
    // Base case: the search window is empty.
    if (low > high) {
        return -1;
    }
    int mid = low + (high - low) / 2;

    if (values[mid] == target) {
        return mid;
    }
    if (values[mid] < target) {
        // Recurse into the right half.
        return binarySearchRecursive(values, mid + 1, high, target);
    }
    // Recurse into the left half.
    return binarySearchRecursive(values, low, mid - 1, target);
}

// --- DEMO ---
int main() {
    int values[] = {2, 4, 6, 8, 10, 12, 14, 16, 18};
    int length = 9;

    std::cout << "binarySearchRecursive(10) = "
              << binarySearchRecursive(values, 0, length - 1, 10) << std::endl;
    std::cout << "binarySearchRecursive(2)  = "
              << binarySearchRecursive(values, 0, length - 1, 2)  << std::endl;
    std::cout << "binarySearchRecursive(18) = "
              << binarySearchRecursive(values, 0, length - 1, 18) << std::endl;
    std::cout << "binarySearchRecursive(5)  = "
              << binarySearchRecursive(values, 0, length - 1, 5)  << std::endl;

    return 0;
}
