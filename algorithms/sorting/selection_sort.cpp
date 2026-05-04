/*
 * Selection Sort
 *
 * Description: Maintain a "sorted prefix" on the left. On each pass, scan
 *              the unsorted suffix to find the minimum and swap it into
 *              the next position of the prefix.
 * Use cases:   Small arrays where minimizing the *number of writes* matters
 *              more than total comparisons (selection sort does at most n-1
 *              swaps total).
 * Time complexity:
 *              Best / Avg / Worst -> O(n^2) (always scans the suffix)
 * Space complexity: O(1) (in place).
 *
 * Interview notes:
 *  - Not stable in its naive form: swapping the min into place can reorder
 *    equal elements.
 *  - Always exactly O(n^2) comparisons regardless of input order — even on
 *    already-sorted arrays. Compare with bubble sort which can early-exit.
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
 * selectionSort
 *  In-place selection sort.
 *  Returns: number of comparisons performed (instructional).
 *  Time complexity: O(n^2).
 */
int selectionSort(int values[], int length) {
    int comparisonCount = 0;
    for (int i = 0; i < length - 1; i = i + 1) {
        // Assume the first unsorted slot holds the minimum; scan forward to confirm.
        int minimumIndex = i;
        for (int j = i + 1; j < length; j = j + 1) {
            comparisonCount = comparisonCount + 1;
            if (values[j] < values[minimumIndex]) {
                minimumIndex = j;
            }
        }
        // Swap the true minimum into position i (skip if it is already there).
        if (minimumIndex != i) {
            int temporary = values[i];
            values[i] = values[minimumIndex];
            values[minimumIndex] = temporary;
        }
    }
    return comparisonCount;
}

// --- DEMO ---
int main() {
    int values[] = {64, 25, 12, 22, 11};
    int length = 5;

    std::cout << "before: ";
    printArray(values, length);
    std::cout << std::endl;

    int comparisons = selectionSort(values, length);

    std::cout << "after : ";
    printArray(values, length);
    std::cout << std::endl;
    std::cout << "comparisons: " << comparisons << std::endl;

    return 0;
}
