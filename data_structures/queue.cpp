/*
 * Queue (circular array-backed)
 *
 * Description: First-In-First-Out container backed by a circular buffer.
 *              The "front" index marks the next element to dequeue, "rear"
 *              marks the next free slot. Both wrap around with modulo.
 * Use cases:   Task / request scheduling, BFS frontier, producer-consumer
 *              buffers, streaming pipelines.
 * Time complexity:
 *              enqueue -> O(1)
 *              dequeue -> O(1)
 *              peek    -> O(1)
 *              isFull  -> O(1)
 * Space complexity: O(capacity).
 *
 * Interview notes:
 *  - Tracking `count` separately makes empty/full checks trivial; without it
 *    you must "waste" one slot to distinguish the two cases.
 *  - The modulo wrap is what makes the queue "circular" and avoids shifting
 *    elements every dequeue.
 *  - Get the wrap math right: rear = (rear + 1) % capacity.
 */

#include <iostream>

class Queue {
private:
    int* data;       // Underlying circular buffer.
    int capacity;    // Total number of slots.
    int front;       // Index of the element to dequeue next.
    int rear;        // Index of the next free slot to enqueue into.
    int count;       // Number of elements currently stored.

public:
    /*
     * Constructor
     *  Allocate the buffer and reset the indices.
     *  Parameters: maxSize - capacity of the queue.
     *  Time complexity: O(1).
     */
    Queue(int maxSize) {
        capacity = maxSize;
        front = 0;
        rear = 0;
        count = 0;
        data = new int[capacity];
    }

    /*
     * Destructor
     *  Free the buffer.
     */
    ~Queue() {
        delete[] data;
    }

    /*
     * enqueue
     *  Add a value at the rear of the queue.
     *  Time complexity: O(1).
     */
    void enqueue(int value) {
        if (isFull()) {
            std::cout << "enqueue(): queue is full, dropping " << value << std::endl;
            return;
        }
        // Write to the rear slot, then advance rear with modulo wrap.
        data[rear] = value;
        rear = (rear + 1) % capacity;
        count = count + 1;
    }

    /*
     * dequeue
     *  Remove and return the element at the front.
     *  Returns: the removed value, or -1 if empty.
     *  Time complexity: O(1).
     */
    int dequeue() {
        if (isEmpty()) {
            std::cout << "dequeue(): queue is empty" << std::endl;
            return -1;
        }
        // Read the value, then advance front with modulo wrap.
        int value = data[front];
        front = (front + 1) % capacity;
        count = count - 1;
        return value;
    }

    /*
     * peek
     *  Return the element at the front without removing it.
     *  Returns: the front value, or -1 if empty.
     *  Time complexity: O(1).
     */
    int peek() {
        if (isEmpty()) {
            std::cout << "peek(): queue is empty" << std::endl;
            return -1;
        }
        return data[front];
    }

    /*
     * isEmpty
     *  Time complexity: O(1).
     */
    bool isEmpty() {
        return count == 0;
    }

    /*
     * isFull
     *  Time complexity: O(1).
     */
    bool isFull() {
        return count == capacity;
    }

    /*
     * size
     *  Time complexity: O(1).
     */
    int size() {
        return count;
    }
};

// --- DEMO ---
int main() {
    Queue queue(4);

    // Fill the queue.
    for (int i = 1; i <= 4; i = i + 1) {
        queue.enqueue(i);
        std::cout << "enqueue " << i << "  size=" << queue.size() << std::endl;
    }

    // Should be reported as full.
    queue.enqueue(99);
    std::cout << "isFull? " << (queue.isFull() ? "yes" : "no") << std::endl;

    // Dequeue two elements then enqueue two more to exercise wrap-around.
    std::cout << "dequeue = " << queue.dequeue() << std::endl;
    std::cout << "dequeue = " << queue.dequeue() << std::endl;

    queue.enqueue(5);
    queue.enqueue(6);

    // Drain the queue; expected order: 3, 4, 5, 6.
    std::cout << "peek = " << queue.peek() << std::endl;
    while (!queue.isEmpty()) {
        std::cout << "dequeue = " << queue.dequeue() << std::endl;
    }

    return 0;
}
