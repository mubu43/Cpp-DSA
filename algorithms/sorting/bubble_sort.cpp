/*
 * Bubble Sort
 *
 * Description: Repeatedly walk the array, swapping adjacent out-of-order
 *              pairs, so the largest unsorted element "bubbles" to the end
 *              of the unsorted region on each pass. Optimization: stop
 *              early if a full pass makes no swaps.
 * Use cases:   Almost never in practice; useful for teaching invariants
 *              and for small or nearly-sorted inputs.
 * Time complexity:
 *              Best  -> O(n)   when input is already sorted (early-exit)
 *              Avg   -> O(n^2)
 *              Worst -> O(n^2)
 * Space complexity: O(1) (in place).
 *
 * Interview notes:
 *  - Stable: equal elements keep their relative order.
 *  - The early-exit flag is what saves the best case; remember to mention it.
 *  - On every outer pass i, the last i elements are already in their final
 *    place, so the inner loop can shrink.
 */

#include <iostream>

/*
 * printArray
 *  Helper for the demo.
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
 * bubbleSort
 *  Sort the array in place using bubble sort with early exit.
 *  Parameters: values - array to sort, length - number of elements.
 *  Returns:    the total number of swaps performed (instructional).
 *  Time complexity: O(n^2) worst case, O(n) on already-sorted input.
 */
int bubbleSort(int values[], int length) {
    int swapCount = 0;
    // After pass i, the last i elements are guaranteed to be in their final spots.
    for (int i = 0; i < length - 1; i = i + 1) {
        bool swappedThisPass = false;
        for (int j = 0; j < length - 1 - i; j = j + 1) {
            // Swap adjacent elements if they are out of order.
            if (values[j] > values[j + 1]) {
                int temporary = values[j];
                values[j] = values[j + 1];
                values[j + 1] = temporary;
                swappedThisPass = true;
                swapCount = swapCount + 1;
            }
        }
        // If the inner loop did no work, the array is fully sorted.
        if (!swappedThisPass) {
            break;
        }
    }
    return swapCount;
}

// --- DEMO ---
int main() {
    int values[] = {5, 1, 4, 2, 8, 0, 3};
    int length = 7;

    std::cout << "before: ";
    printArray(values, length);
    std::cout << std::endl;

    int swaps = bubbleSort(values, length);

    std::cout << "after : ";
    printArray(values, length);
    std::cout << std::endl;
    std::cout << "swaps performed: " << swaps << std::endl;

    return 0;
}
