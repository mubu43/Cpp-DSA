/*
 * Merge Sort
 *
 * Description: Divide the array into halves, sort each half recursively,
 *              then merge the two sorted halves into one sorted array.
 * Use cases:   Stable sort with guaranteed O(n log n); great for linked
 *              lists (no random access needed) and external sorting where
 *              data does not fit in memory.
 * Time complexity:
 *              Best / Avg / Worst -> O(n log n)
 * Space complexity: O(n) (the auxiliary buffer used to merge).
 *
 * Interview notes:
 *  - Stable.
 *  - Recursion depth is O(log n); watch the stack on huge inputs.
 *  - Be ready to write merge by hand: it is the heart of the algorithm and
 *    appears in many other problems (k-way merge, count inversions).
 */

#include <iostream>

// We track the merge step count via this global so the demo can report it.
static int mergeStepCount = 0;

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
 * merge
 *  Merge values[leftStart..mid] and values[mid+1..rightEnd] (both sorted)
 *  into a single sorted segment in place.
 *  Time complexity: O(n) where n = rightEnd - leftStart + 1.
 */
void merge(int values[], int leftStart, int mid, int rightEnd) {
    int leftLength = mid - leftStart + 1;
    int rightLength = rightEnd - mid;

    // Allocate temporary buffers for the two halves.
    int* leftBuffer = new int[leftLength];
    int* rightBuffer = new int[rightLength];
    for (int i = 0; i < leftLength; i = i + 1) {
        leftBuffer[i] = values[leftStart + i];
    }
    for (int j = 0; j < rightLength; j = j + 1) {
        rightBuffer[j] = values[mid + 1 + j];
    }

    int leftIndex = 0;
    int rightIndex = 0;
    int writeIndex = leftStart;

    // Walk both buffers, always writing the smaller front element next.
    while (leftIndex < leftLength && rightIndex < rightLength) {
        if (leftBuffer[leftIndex] <= rightBuffer[rightIndex]) {
            // <= keeps the sort stable: equal items from the left half come first.
            values[writeIndex] = leftBuffer[leftIndex];
            leftIndex = leftIndex + 1;
        } else {
            values[writeIndex] = rightBuffer[rightIndex];
            rightIndex = rightIndex + 1;
        }
        writeIndex = writeIndex + 1;
        mergeStepCount = mergeStepCount + 1;
    }
    // Drain whichever buffer still has leftovers.
    while (leftIndex < leftLength) {
        values[writeIndex] = leftBuffer[leftIndex];
        leftIndex = leftIndex + 1;
        writeIndex = writeIndex + 1;
        mergeStepCount = mergeStepCount + 1;
    }
    while (rightIndex < rightLength) {
        values[writeIndex] = rightBuffer[rightIndex];
        rightIndex = rightIndex + 1;
        writeIndex = writeIndex + 1;
        mergeStepCount = mergeStepCount + 1;
    }

    delete[] leftBuffer;
    delete[] rightBuffer;
}

/*
 * mergeSortHelper
 *  Recursive driver.
 *  Time complexity: O(n log n).
 */
void mergeSortHelper(int values[], int leftStart, int rightEnd) {
    if (leftStart >= rightEnd) {
        return;          // Single-element (or empty) segment is already sorted.
    }
    // Use this form to avoid integer overflow on very large indices.
    int mid = leftStart + (rightEnd - leftStart) / 2;
    mergeSortHelper(values, leftStart, mid);
    mergeSortHelper(values, mid + 1, rightEnd);
    merge(values, leftStart, mid, rightEnd);
}

/*
 * mergeSort
 *  Public entry point.
 *  Time complexity: O(n log n).
 */
void mergeSort(int values[], int length) {
    if (length <= 1) {
        return;
    }
    mergeSortHelper(values, 0, length - 1);
}

// --- DEMO ---
int main() {
    int values[] = {38, 27, 43, 3, 9, 82, 10};
    int length = 7;

    std::cout << "before: ";
    printArray(values, length);
    std::cout << std::endl;

    mergeSort(values, length);

    std::cout << "after : ";
    printArray(values, length);
    std::cout << std::endl;
    std::cout << "merge write steps: " << mergeStepCount << std::endl;

    return 0;
}
