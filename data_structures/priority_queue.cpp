/*
 * Priority Queue (built on top of a min heap)
 *
 * Description: A queue where each element has an integer priority. Lower
 *              priority values come out first (min-priority queue). The
 *              underlying storage is a binary heap stored in a flat array
 *              of (priority, value) pairs kept in two parallel arrays so we
 *              do not pull in any STL containers.
 * Use cases:   Dijkstra/A*, event simulation, task scheduling, Huffman
 *              coding, k-way merge.
 * Time complexity:
 *              enqueue    -> O(log n)
 *              dequeue    -> O(log n)
 *              peek       -> O(1)
 *              isEmpty    -> O(1)
 * Space complexity: O(n).
 *
 * Interview notes:
 *  - "Priority queue" is an *abstract* type; the heap is just one common
 *    implementation. You could also back it with a sorted list (O(n) ops)
 *    or a balanced BST (O(log n)).
 *  - Stability is not free: equal-priority items can come out in any order
 *    unless you also store insertion counters as a tiebreaker.
 */

#include <iostream>

class PriorityQueue {
private:
    int* priorities;       // Heap-ordered priorities; smaller is "higher priority".
    int* values;           // Parallel array of associated payload values.
    int capacity;
    int count;

    /*
     * swap
     *  Swap both priority and value at two indices to keep the arrays aligned.
     *  Time complexity: O(1).
     */
    void swap(int firstIndex, int secondIndex) {
        int temporaryPriority = priorities[firstIndex];
        priorities[firstIndex] = priorities[secondIndex];
        priorities[secondIndex] = temporaryPriority;

        int temporaryValue = values[firstIndex];
        values[firstIndex] = values[secondIndex];
        values[secondIndex] = temporaryValue;
    }

    /*
     * heapifyUp
     *  Time complexity: O(log n).
     */
    void heapifyUp(int index) {
        while (index > 0) {
            int parentIndex = (index - 1) / 2;
            // Smaller priority means closer to the root (min-priority queue).
            if (priorities[index] < priorities[parentIndex]) {
                swap(index, parentIndex);
                index = parentIndex;
            } else {
                break;
            }
        }
    }

    /*
     * heapifyDown
     *  Time complexity: O(log n).
     */
    void heapifyDown(int index) {
        while (true) {
            int leftChild = 2 * index + 1;
            int rightChild = 2 * index + 2;
            int smallestIndex = index;

            if (leftChild < count && priorities[leftChild] < priorities[smallestIndex]) {
                smallestIndex = leftChild;
            }
            if (rightChild < count && priorities[rightChild] < priorities[smallestIndex]) {
                smallestIndex = rightChild;
            }
            if (smallestIndex == index) {
                break;
            }
            swap(index, smallestIndex);
            index = smallestIndex;
        }
    }

public:
    PriorityQueue(int maxSize) {
        capacity = maxSize;
        count = 0;
        priorities = new int[capacity];
        values = new int[capacity];
    }

    ~PriorityQueue() {
        delete[] priorities;
        delete[] values;
    }

    /*
     * enqueue
     *  Insert (priority, value) and bubble up.
     *  Time complexity: O(log n).
     */
    void enqueue(int priority, int value) {
        if (count == capacity) {
            std::cout << "enqueue(): priority queue is full" << std::endl;
            return;
        }
        priorities[count] = priority;
        values[count] = value;
        count = count + 1;
        heapifyUp(count - 1);
    }

    /*
     * dequeue
     *  Remove and return the highest-priority value (smallest priority number).
     *  Returns: the payload value, or -1 if empty.
     *  Time complexity: O(log n).
     */
    int dequeue() {
        if (count == 0) {
            std::cout << "dequeue(): priority queue is empty" << std::endl;
            return -1;
        }
        int topValue = values[0];
        count = count - 1;
        if (count > 0) {
            // Move last element to the root and sift down.
            priorities[0] = priorities[count];
            values[0] = values[count];
            heapifyDown(0);
        }
        return topValue;
    }

    /*
     * peek
     *  Return the next-to-pop value without removing.
     *  Time complexity: O(1).
     */
    int peek() {
        if (count == 0) {
            return -1;
        }
        return values[0];
    }

    bool isEmpty() {
        return count == 0;
    }
    int size() {
        return count;
    }
};

// --- DEMO ---
int main() {
    PriorityQueue queue(8);

    // (priority, value): smaller priority dequeues first.
    queue.enqueue(5, 100);
    queue.enqueue(1, 200);
    queue.enqueue(3, 300);
    queue.enqueue(2, 400);
    queue.enqueue(4, 500);

    std::cout << "peek = " << queue.peek() << " (should be 200, priority 1)" << std::endl;

    std::cout << "dequeue order: ";
    while (!queue.isEmpty()) {
        std::cout << queue.dequeue() << " ";
    }
    std::cout << std::endl;

    return 0;
}
