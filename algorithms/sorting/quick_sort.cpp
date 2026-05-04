/*
 * Quick Sort (Lomuto partition scheme)
 *
 * Description: Pick a pivot, partition the array so everything <= pivot
 *              ends up on its left and everything > pivot on its right,
 *              then recurse into both sides.
 * Use cases:   In-place comparison sort with great cache behavior; the
 *              go-to algorithm for unstable sorts in std::sort hybrids.
 * Time complexity:
 *              Best / Avg -> O(n log n)
 *              Worst      -> O(n^2)  (already sorted + bad pivot choice)
 * Space complexity: O(log n) recursion average; O(n) worst case.
 *
 * Interview notes:
 *  - Not stable.
 *  - Pivot choice matters: random pivot or median-of-three avoids the
 *    worst case in practice.
 *  - The Lomuto scheme is easier to code; Hoare's is faster on average
 *    but trickier to get right.
 */

#include <iostream>

// Track work done so the demo can report it.
static int swapCount = 0;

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
 * swap
 *  Time complexity: O(1).
 */
void swap(int values[], int firstIndex, int secondIndex) {
    int temporary = values[firstIndex];
    values[firstIndex] = values[secondIndex];
    values[secondIndex] = temporary;
    swapCount = swapCount + 1;
}

/*
 * partition (Lomuto)
 *  Use values[high] as the pivot. After this returns, every element with
 *  index <= return value is <= pivot, every element with index > return
 *  value is > pivot.
 *  Returns: the final index of the pivot.
 *  Time complexity: O(n).
 */
int partition(int values[], int low, int high) {
    int pivotValue = values[high];
    // `storeIndex` marks the boundary: everything before it is <= pivot.
    int storeIndex = low - 1;

    for (int j = low; j < high; j = j + 1) {
        if (values[j] <= pivotValue) {
            // Grow the "<= pivot" region by swapping the small element forward.
            storeIndex = storeIndex + 1;
            swap(values, storeIndex, j);
        }
    }
    // Place the pivot just after the "<= pivot" region.
    swap(values, storeIndex + 1, high);
    return storeIndex + 1;
}

/*
 * quickSortHelper
 *  Recursive driver.
 *  Time complexity: O(n log n) average.
 */
void quickSortHelper(int values[], int low, int high) {
    if (low >= high) {
        return;
    }
    int pivotIndex = partition(values, low, high);
    // The pivot is now in its final position; recurse on both sides.
    quickSortHelper(values, low, pivotIndex - 1);
    quickSortHelper(values, pivotIndex + 1, high);
}

/*
 * quickSort
 *  Public entry point.
 *  Time complexity: O(n log n) average.
 */
void quickSort(int values[], int length) {
    if (length <= 1) {
        return;
    }
    quickSortHelper(values, 0, length - 1);
}

// --- DEMO ---
int main() {
    int values[] = {10, 7, 8, 9, 1, 5, 3, 6, 2};
    int length = 9;

    std::cout << "before: ";
    printArray(values, length);
    std::cout << std::endl;

    quickSort(values, length);

    std::cout << "after : ";
    printArray(values, length);
    std::cout << std::endl;
    std::cout << "swaps performed: " << swapCount << std::endl;

    return 0;
}
