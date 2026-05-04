/*
 * Min Heap (array-backed)
 *
 * Description: A complete binary tree stored implicitly in a 0-indexed array.
 *              For a node at index i:
 *                parent = (i - 1) / 2
 *                left   = 2 * i + 1
 *                right  = 2 * i + 2
 *              Heap order: every parent is <= its children.
 * Use cases:   Priority queues, scheduling, Dijkstra's algorithm, k-th
 *              smallest queries, merging k sorted lists.
 * Time complexity:
 *              insert       -> O(log n)
 *              extractMin   -> O(log n)
 *              peekMin      -> O(1)
 *              heapifyUp    -> O(log n)
 *              heapifyDown  -> O(log n)
 *              buildHeap    -> O(n) (Floyd's bottom-up sift-down)
 * Space complexity: O(n).
 *
 * Interview notes:
 *  - "Why is buildHeap O(n) instead of O(n log n)?" The expensive sift-downs
 *    happen near the root, where there are few nodes; the math works out
 *    to a geometric series.
 *  - Off-by-one bugs in parent/child math are the #1 source of heap bugs.
 *  - Always restore the heap invariant from the *changed* node, both up and
 *    down, depending on which operation you ran.
 */

#include <iostream>

class MinHeap {
private:
    int* data;
    int capacity;
    int count;     // Number of elements currently stored.

    /*
     * swap
     *  Helper to swap two elements by index.
     *  Time complexity: O(1).
     */
    void swap(int firstIndex, int secondIndex) {
        int temporary = data[firstIndex];
        data[firstIndex] = data[secondIndex];
        data[secondIndex] = temporary;
    }

    /*
     * heapifyUp
     *  Bubble the element at `index` upward while it is smaller than its parent.
     *  Time complexity: O(log n).
     */
    void heapifyUp(int index) {
        // Stop at the root or the moment heap order is satisfied.
        while (index > 0) {
            int parentIndex = (index - 1) / 2;
            if (data[index] < data[parentIndex]) {
                swap(index, parentIndex);
                index = parentIndex;
            } else {
                break;
            }
        }
    }

    /*
     * heapifyDown
     *  Sink the element at `index` downward by swapping with its smaller child.
     *  Time complexity: O(log n).
     */
    void heapifyDown(int index) {
        while (true) {
            int leftChild = 2 * index + 1;
            int rightChild = 2 * index + 2;
            int smallestIndex = index;

            // Find the smallest among parent and children that exist.
            if (leftChild < count && data[leftChild] < data[smallestIndex]) {
                smallestIndex = leftChild;
            }
            if (rightChild < count && data[rightChild] < data[smallestIndex]) {
                smallestIndex = rightChild;
            }
            // If the parent is already smallest, the heap property holds.
            if (smallestIndex == index) {
                break;
            }
            swap(index, smallestIndex);
            index = smallestIndex;
        }
    }

public:
    /*
     * Constructor
     *  Allocate the buffer.
     *  Time complexity: O(1).
     */
    MinHeap(int maxSize) {
        capacity = maxSize;
        count = 0;
        data = new int[capacity];
    }

    /*
     * Destructor
     */
    ~MinHeap() {
        delete[] data;
    }

    /*
     * insert
     *  Add a value at the end and sift it up to restore heap order.
     *  Time complexity: O(log n).
     */
    void insert(int value) {
        if (count == capacity) {
            std::cout << "insert(): heap is full" << std::endl;
            return;
        }
        data[count] = value;        // Place at the end.
        count = count + 1;
        heapifyUp(count - 1);       // Restore the heap property.
    }

    /*
     * extractMin
     *  Remove and return the minimum element.
     *  Returns: the smallest value, or -1 if empty.
     *  Time complexity: O(log n).
     */
    int extractMin() {
        if (count == 0) {
            std::cout << "extractMin(): heap is empty" << std::endl;
            return -1;
        }
        // Save the root, then move the last element into the root and sift down.
        int minimumValue = data[0];
        count = count - 1;
        if (count > 0) {
            data[0] = data[count];
            heapifyDown(0);
        }
        return minimumValue;
    }

    /*
     * peekMin
     *  Return the minimum without removing it.
     *  Time complexity: O(1).
     */
    int peekMin() {
        if (count == 0) {
            return -1;
        }
        return data[0];
    }

    /*
     * buildHeap
     *  Replace contents with the given values, then heapify in O(n).
     *  Floyd's algorithm: sift-down from the last non-leaf to the root.
     *  Time complexity: O(n).
     */
    void buildHeap(int values[], int length) {
        if (length > capacity) {
            std::cout << "buildHeap(): too many values" << std::endl;
            return;
        }
        // Copy raw values in.
        for (int i = 0; i < length; i = i + 1) {
            data[i] = values[i];
        }
        count = length;
        // Last non-leaf is at index (length / 2) - 1.
        for (int i = (length / 2) - 1; i >= 0; i = i - 1) {
            heapifyDown(i);
        }
    }

    /*
     * size / isEmpty
     */
    int size() {
        return count;
    }
    bool isEmpty() {
        return count == 0;
    }

    /*
     * print
     *  Print the underlying array (level-order layout of the tree).
     *  Time complexity: O(n).
     */
    void print() {
        std::cout << "[";
        for (int i = 0; i < count; i = i + 1) {
            std::cout << data[i];
            if (i != count - 1) {
                std::cout << ", ";
            }
        }
        std::cout << "]" << std::endl;
    }
};

// --- DEMO ---
int main() {
    MinHeap heap(16);

    // buildHeap from an unsorted array.
    int initial[] = {9, 4, 7, 1, 0, 3, 8, 2};
    heap.buildHeap(initial, 8);
    std::cout << "after buildHeap: ";
    heap.print();
    std::cout << "min = " << heap.peekMin() << std::endl;

    // Insert two more values.
    heap.insert(-5);
    heap.insert(6);
    std::cout << "after inserts: ";
    heap.print();

    // Extract everything; values come out in ascending order.
    std::cout << "extract order: ";
    while (!heap.isEmpty()) {
        std::cout << heap.extractMin() << " ";
    }
    std::cout << std::endl;

    return 0;
}
