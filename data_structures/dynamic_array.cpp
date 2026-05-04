/*
 * Dynamic Array
 *
 * Description: A heap-allocated array that grows automatically when it runs
 *              out of space. Capacity doubles whenever a push would overflow.
 *              The user-visible "size" is how many elements are stored; the
 *              "capacity" is how many slots the underlying buffer holds.
 * Use cases:   Whenever you need a list with random access but do not know
 *              the final size in advance. Foundation for std::vector.
 * Time complexity:
 *              push  -> amortized O(1) (occasional O(n) on resize)
 *              pop   -> O(1)
 *              get   -> O(1)
 *              resize-> O(n) (copies every element to a new buffer)
 * Space complexity: O(n) where n is current capacity.
 *
 * Interview notes:
 *  - Be ready to explain *amortized* O(1) push: doubling makes the total
 *    cost of n pushes O(n), so each push averages O(1).
 *  - Watch out for off-by-one errors in pop and bounds checks in get.
 *  - Always free the old buffer after copying into the new one.
 */

#include <iostream>

class DynamicArray {
private:
    int* data;       // Raw pointer to the heap buffer holding the elements.
    int size;        // Number of elements currently stored.
    int capacity;    // Number of slots the buffer can hold before resizing.

    /*
     * resize
     *  Allocate a new buffer of the requested capacity, copy existing
     *  elements over, and free the old one.
     *  Parameters: newCapacity - desired number of slots in the new buffer.
     *  Returns:    nothing.
     *  Time complexity: O(n).
     */
    void resize(int newCapacity) {
        // Allocate a fresh buffer; we will hand the old one back to the heap below.
        int* newData = new int[newCapacity];
        // Copy each existing element into the new buffer in the same order.
        for (int i = 0; i < size; i = i + 1) {
            newData[i] = data[i];
        }
        // Free the old buffer to avoid leaking it.
        delete[] data;
        // Swap in the new buffer and update the recorded capacity.
        data = newData;
        capacity = newCapacity;
    }

public:
    /*
     * Constructor
     *  Initializes an empty array with a small starting capacity.
     *  Time complexity: O(1) plus the cost of the initial allocation.
     */
    DynamicArray() {
        // Style rule: initialize members in the body using `=`, no initializer list.
        capacity = 4;            // Start small; grows as needed.
        size = 0;                // No elements yet.
        data = new int[capacity];
    }

    /*
     * Destructor
     *  Releases the heap buffer.
     *  Time complexity: O(1) for the pointer, O(n) under the hood for the heap.
     */
    ~DynamicArray() {
        delete[] data;
    }

    /*
     * push
     *  Append a value to the end, doubling capacity first if full.
     *  Parameters: value - the integer to append.
     *  Returns:    nothing.
     *  Time complexity: amortized O(1).
     */
    void push(int value) {
        // If we are out of room, double capacity before writing.
        if (size == capacity) {
            resize(capacity * 2);
        }
        // Place the new element in the next free slot, then advance size.
        data[size] = value;
        size = size + 1;
    }

    /*
     * pop
     *  Remove and return the last element. Caller must check isEmpty first.
     *  Returns:    the removed value, or -1 if the array is empty.
     *  Time complexity: O(1).
     */
    int pop() {
        // Guard against popping an empty array; return a sentinel rather than crashing.
        if (size == 0) {
            std::cout << "pop(): array is empty" << std::endl;
            return -1;
        }
        // Decrement size first so we can index the last element directly.
        size = size - 1;
        return data[size];
    }

    /*
     * get
     *  Return the element at the given index with bounds checking.
     *  Parameters: index - position to read.
     *  Returns:    the stored value, or -1 if out of range.
     *  Time complexity: O(1).
     */
    int get(int index) {
        // Bounds check protects against reading garbage past size.
        if (index < 0 || index >= size) {
            std::cout << "get(): index " << index << " out of range" << std::endl;
            return -1;
        }
        return data[index];
    }

    /*
     * getSize
     *  Returns the number of elements currently stored.
     *  Time complexity: O(1).
     */
    int getSize() {
        return size;
    }

    /*
     * getCapacity
     *  Returns the underlying buffer capacity (useful to observe doubling).
     *  Time complexity: O(1).
     */
    int getCapacity() {
        return capacity;
    }

    /*
     * print
     *  Print the array contents in [a, b, c] form for demos.
     *  Time complexity: O(n).
     */
    void print() {
        std::cout << "[";
        for (int i = 0; i < size; i = i + 1) {
            std::cout << data[i];
            if (i != size - 1) {
                std::cout << ", ";
            }
        }
        std::cout << "]";
    }
};

// --- DEMO ---
int main() {
    DynamicArray array;
    std::cout << "Initial capacity: " << array.getCapacity() << std::endl;

    // Push enough values to trigger at least one resize (capacity starts at 4).
    for (int i = 1; i <= 6; i = i + 1) {
        array.push(i * 10);
        std::cout << "After push " << (i * 10)
                  << "  size=" << array.getSize()
                  << "  capacity=" << array.getCapacity()
                  << "  contents=";
        array.print();
        std::cout << std::endl;
    }

    // Random access through get().
    std::cout << "get(0) = " << array.get(0) << std::endl;
    std::cout << "get(3) = " << array.get(3) << std::endl;
    std::cout << "get(99) = " << array.get(99) << std::endl;

    // Pop a couple of values off the end.
    std::cout << "pop() = " << array.pop() << std::endl;
    std::cout << "pop() = " << array.pop() << std::endl;
    std::cout << "Final contents: ";
    array.print();
    std::cout << std::endl;

    return 0;
}
