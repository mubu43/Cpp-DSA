/*
 * Dutch National Flag (3-way partition)
 *
 * Description: Given an array containing only the values 0, 1, and 2, sort
 *              it in place in a single linear pass. Maintain three regions
 *              with three pointers:
 *                values[0..low-1]      = 0s
 *                values[low..mid-1]    = 1s
 *                values[mid..high]     = unknown
 *                values[high+1..n-1]   = 2s
 * Use cases:   Quicksort 3-way partition (handles duplicate keys), sorting
 *              by category, partitioning RGB pixels, any 3-bucket sort.
 * Time complexity: O(n).
 * Space complexity: O(1).
 *
 * Interview notes:
 *  - Be careful when you swap values[mid] with values[high]: do *not*
 *    advance `mid` afterward because the new values[mid] is still unknown.
 *  - This generalizes to k-way partition but loses its elegance; for
 *    counts beyond 3, counting sort is usually clearer.
 */

#include <iostream>

/*
 * printArray
 *  Time complexity: O(n).
 */
void printArray(int values[], int length) {
    std::cout << "[";
    for (int i = 0; i < length; i = i + 1) {
        std::cout << values[i];
        if (i != length - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

/*
 * dutchFlagSort
 *  In-place 3-way partition for an array containing only 0, 1, 2.
 *  Time complexity: O(n).
 */
void dutchFlagSort(int values[], int length) {
    int low = 0;            // Boundary: values[0..low-1] are 0s.
    int mid = 0;            // Cursor: values[mid..high] are unknown.
    int high = length - 1;  // Boundary: values[high+1..n-1] are 2s.

    while (mid <= high) {
        if (values[mid] == 0) {
            // Swap into the "0s" region; both pointers advance.
            int temporary = values[low];
            values[low] = values[mid];
            values[mid] = temporary;
            low = low + 1;
            mid = mid + 1;
        } else if (values[mid] == 1) {
            // Already in the right region; just advance.
            mid = mid + 1;
        } else {
            // values[mid] == 2: swap into the "2s" region. Do NOT advance
            // mid because the value just swapped in is still unknown.
            int temporary = values[mid];
            values[mid] = values[high];
            values[high] = temporary;
            high = high - 1;
        }
    }
}

// --- DEMO ---
int main() {
    int values[] = {2, 0, 2, 1, 1, 0, 1, 2, 0};
    int length = 9;

    std::cout << "before: ";
    printArray(values, length);
    std::cout << std::endl;

    dutchFlagSort(values, length);

    std::cout << "after : ";
    printArray(values, length);
    std::cout << std::endl;

    return 0;
}
