/*
 * Binary Search (iterative)
 *
 * Description: On a *sorted* array, repeatedly inspect the middle element
 *              and discard the half that cannot contain the target. Each
 *              step halves the remaining search range.
 * Use cases:   Lookup in sorted arrays, lower/upper bound queries, "binary
 *              search on the answer" pattern.
 * Time complexity:
 *              Best  -> O(1)
 *              Avg   -> O(log n)
 *              Worst -> O(log n)
 * Space complexity: O(1).
 *
 * Interview notes:
 *  - The array must be sorted; this is the usual unstated precondition.
 *  - Compute the midpoint as `low + (high - low) / 2` to avoid overflow.
 *  - The boundary conditions (<= vs <, mid + 1, mid - 1) are notoriously
 *    easy to get wrong; trace through small examples on paper.
 */

#include <iostream>

/*
 * binarySearchIterative
 *  Find `target` in a sorted array; return its index or -1.
 *  Parameters: values - sorted ascending array, length, target.
 *  Time complexity: O(log n).
 */
int binarySearchIterative(int values[], int length, int target) {
    int low = 0;
    int high = length - 1;

    while (low <= high) {
        // Avoid overflow that (low + high) / 2 can produce on huge arrays.
        int mid = low + (high - low) / 2;

        if (values[mid] == target) {
            return mid;
        }
        if (values[mid] < target) {
            // Target must be in the right half.
            low = mid + 1;
        } else {
            // Target must be in the left half.
            high = mid - 1;
        }
    }
    return -1;
}

// --- DEMO ---
int main() {
    int values[] = {1, 3, 5, 7, 9, 11, 13, 15};
    int length = 8;

    std::cout << "binarySearch(7)  = " << binarySearchIterative(values, length, 7)  << std::endl;
    std::cout << "binarySearch(1)  = " << binarySearchIterative(values, length, 1)  << std::endl;
    std::cout << "binarySearch(15) = " << binarySearchIterative(values, length, 15) << std::endl;
    std::cout << "binarySearch(8)  = " << binarySearchIterative(values, length, 8)  << std::endl;

    return 0;
}
