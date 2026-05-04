/*
 * Max Heap (array-backed)
 *
 * Description: Same shape as a min heap but with the heap order inverted:
 *              every parent is >= its children. The maximum is always at
 *              the root.
 * Use cases:   Priority queues that pop the largest first, top-K largest
 *              problems, heap sort building block.
 * Time complexity:
 *              insert       -> O(log n)
 *              extractMax   -> O(log n)
 *              peekMax      -> O(1)
 *              heapifyUp    -> O(log n)
 *              heapifyDown  -> O(log n)
 *              buildHeap    -> O(n)
 * Space complexity: O(n).
 *
 * Interview notes:
 *  - The only difference from a min heap is flipping every comparison.
 *  - C++'s std::priority_queue is a max heap by default — confusion with
 *    custom comparators is a common interview gotcha.
 */

#include <iostream>

class MaxHeap {
private:
    int* data;
    int capacity;
    int count;

    /*
     * swap
     *  Time complexity: O(1).
     */
    void swap(int firstIndex, int secondIndex) {
        int temporary = data[firstIndex];
        data[firstIndex] = data[secondIndex];
        data[secondIndex] = temporary;
    }

    /*
     * heapifyUp
     *  Bubble up while the element is greater than its parent.
     *  Time complexity: O(log n).
     */
    void heapifyUp(int index) {
        while (index > 0) {
            int parentIndex = (index - 1) / 2;
            if (data[index] > data[parentIndex]) {
                swap(index, parentIndex);
                index = parentIndex;
            } else {
                break;
            }
        }
    }

    /*
     * heapifyDown
     *  Sink down by swapping with the larger child.
     *  Time complexity: O(log n).
     */
    void heapifyDown(int index) {
        while (true) {
            int leftChild = 2 * index + 1;
            int rightChild = 2 * index + 2;
            int largestIndex = index;

            if (leftChild < count && data[leftChild] > data[largestIndex]) {
                largestIndex = leftChild;
            }
            if (rightChild < count && data[rightChild] > data[largestIndex]) {
                largestIndex = rightChild;
            }
            if (largestIndex == index) {
                break;
            }
            swap(index, largestIndex);
            index = largestIndex;
        }
    }

public:
    MaxHeap(int maxSize) {
        capacity = maxSize;
        count = 0;
        data = new int[capacity];
    }

    ~MaxHeap() {
        delete[] data;
    }

    /*
     * insert
     *  Append at the end and bubble up.
     *  Time complexity: O(log n).
     */
    void insert(int value) {
        if (count == capacity) {
            std::cout << "insert(): heap is full" << std::endl;
            return;
        }
        data[count] = value;
        count = count + 1;
        heapifyUp(count - 1);
    }

    /*
     * extractMax
     *  Remove and return the maximum.
     *  Returns: the largest value, or -1 if empty.
     *  Time complexity: O(log n).
     */
    int extractMax() {
        if (count == 0) {
            std::cout << "extractMax(): heap is empty" << std::endl;
            return -1;
        }
        int maximumValue = data[0];
        count = count - 1;
        if (count > 0) {
            // Move last element to root and sift down to restore heap order.
            data[0] = data[count];
            heapifyDown(0);
        }
        return maximumValue;
    }

    /*
     * peekMax
     *  Time complexity: O(1).
     */
    int peekMax() {
        if (count == 0) {
            return -1;
        }
        return data[0];
    }

    /*
     * buildHeap
     *  Floyd's bottom-up sift-down build, O(n).
     */
    void buildHeap(int values[], int length) {
        if (length > capacity) {
            std::cout << "buildHeap(): too many values" << std::endl;
            return;
        }
        for (int i = 0; i < length; i = i + 1) {
            data[i] = values[i];
        }
        count = length;
        for (int i = (length / 2) - 1; i >= 0; i = i - 1) {
            heapifyDown(i);
        }
    }

    int size() {
        return count;
    }
    bool isEmpty() {
        return count == 0;
    }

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
    MaxHeap heap(16);

    int initial[] = {3, 1, 6, 5, 2, 4};
    heap.buildHeap(initial, 6);
    std::cout << "after buildHeap: ";
    heap.print();
    std::cout << "max = " << heap.peekMax() << std::endl;

    heap.insert(10);
    heap.insert(0);
    std::cout << "after inserts: ";
    heap.print();

    std::cout << "extract order (descending): ";
    while (!heap.isEmpty()) {
        std::cout << heap.extractMax() << " ";
    }
    std::cout << std::endl;

    return 0;
}
