/*
 * Heap Sort
 *
 * Description: Build a max heap in place, then repeatedly swap the root
 *              (current maximum) with the last unsorted element and
 *              sift-down to restore the heap on the shrinking prefix.
 *              The result is sorted ascending.
 * Use cases:   In-place O(n log n) sort with no auxiliary memory; useful
 *              when worst-case guarantees matter and stability does not.
 * Time complexity:
 *              Best / Avg / Worst -> O(n log n)
 * Space complexity: O(1).
 *
 * Interview notes:
 *  - Not stable.
 *  - Worse cache behavior than quicksort, which is why std::sort prefers
 *    quicksort hybrids.
 *  - buildHeap is O(n); the n extracts dominate at O(n log n).
 */

#include <iostream>

// Track work done so the demo can report it.
static int siftCount = 0;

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
 * heapifyDown
 *  Sift the element at `index` down through a max-heap of `heapSize` elems.
 *  Time complexity: O(log n).
 */
void heapifyDown(int values[], int heapSize, int index) {
    while (true) {
        int leftChild = 2 * index + 1;
        int rightChild = 2 * index + 2;
        int largestIndex = index;

        // Pick the larger of parent and existing children.
        if (leftChild < heapSize && values[leftChild] > values[largestIndex]) {
            largestIndex = leftChild;
        }
        if (rightChild < heapSize && values[rightChild] > values[largestIndex]) {
            largestIndex = rightChild;
        }
        // Heap order already holds.
        if (largestIndex == index) {
            break;
        }
        int temporary = values[index];
        values[index] = values[largestIndex];
        values[largestIndex] = temporary;
        index = largestIndex;
        siftCount = siftCount + 1;
    }
}

/*
 * heapSort
 *  Sort the array in place using heap sort.
 *  Time complexity: O(n log n).
 */
void heapSort(int values[], int length) {
    // Phase 1: build a max heap in place using Floyd's bottom-up sift-down.
    for (int i = (length / 2) - 1; i >= 0; i = i - 1) {
        heapifyDown(values, length, i);
    }
    // Phase 2: repeatedly move the max to the end and shrink the heap.
    for (int end = length - 1; end > 0; end = end - 1) {
        int temporary = values[0];
        values[0] = values[end];
        values[end] = temporary;
        // The unsorted prefix now has `end` elements; restore heap order.
        heapifyDown(values, end, 0);
    }
}

// --- DEMO ---
int main() {
    int values[] = {12, 11, 13, 5, 6, 7};
    int length = 6;

    std::cout << "before: ";
    printArray(values, length);
    std::cout << std::endl;

    heapSort(values, length);

    std::cout << "after : ";
    printArray(values, length);
    std::cout << std::endl;
    std::cout << "sift steps: " << siftCount << std::endl;

    return 0;
}
