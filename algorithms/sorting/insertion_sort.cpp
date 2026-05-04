/*
 * Insertion Sort
 *
 * Description: Build a sorted prefix one element at a time. For each new
 *              element, slide it leftward past larger neighbors until it
 *              lands in the right spot. Like sorting a hand of cards.
 * Use cases:   Excellent on small or nearly-sorted inputs; used as the
 *              base case inside hybrid algorithms (e.g., introsort,
 *              Timsort).
 * Time complexity:
 *              Best  -> O(n)   (already sorted)
 *              Avg   -> O(n^2)
 *              Worst -> O(n^2)
 * Space complexity: O(1).
 *
 * Interview notes:
 *  - Stable.
 *  - Adaptive: runs proportional to the number of inversions in the input.
 *  - Many sort implementations switch to insertion sort for sub-arrays
 *    smaller than ~16 elements.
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
 * insertionSort
 *  Sort in place using insertion sort.
 *  Returns: number of shifts performed.
 *  Time complexity: O(n^2) worst, O(n) best.
 */
int insertionSort(int values[], int length) {
    int shiftCount = 0;
    // values[0..i-1] is the sorted prefix; we insert values[i] into it.
    for (int i = 1; i < length; i = i + 1) {
        int currentValue = values[i];
        int j = i - 1;

        // Shift larger neighbors one step right to open a gap.
        while (j >= 0 && values[j] > currentValue) {
            values[j + 1] = values[j];
            j = j - 1;
            shiftCount = shiftCount + 1;
        }
        // Drop the captured value into the gap.
        values[j + 1] = currentValue;
    }
    return shiftCount;
}

// --- DEMO ---
int main() {
    int values[] = {12, 11, 13, 5, 6};
    int length = 5;

    std::cout << "before: ";
    printArray(values, length);
    std::cout << std::endl;

    int shifts = insertionSort(values, length);

    std::cout << "after : ";
    printArray(values, length);
    std::cout << std::endl;
    std::cout << "shifts performed: " << shifts << std::endl;

    return 0;
}
