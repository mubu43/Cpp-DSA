/*
 * Stack (array-backed)
 *
 * Description: Last-In-First-Out container backed by a fixed-capacity array.
 *              push adds on the top, pop removes from the top, peek inspects
 *              the top without removing it.
 * Use cases:   Function call stacks, undo histories, expression evaluation,
 *              backtracking search, balanced-bracket checking.
 * Time complexity:
 *              push    -> O(1)
 *              pop     -> O(1)
 *              peek    -> O(1)
 *              isEmpty -> O(1)
 * Space complexity: O(capacity).
 *
 * Interview notes:
 *  - Using a `top` index that points at the next free slot makes push/pop
 *    symmetric and avoids special-casing the empty stack.
 *  - Always guard pop and peek against an empty stack.
 *  - For unbounded stacks, swap the array for a linked list or a dynamic
 *    array; the algorithmic complexity stays the same.
 */

#include <iostream>

class Stack {
private:
    int* data;       // Underlying buffer holding the elements.
    int capacity;    // Maximum number of elements before overflow.
    int topIndex;    // Index of the next free slot (also == element count).

public:
    /*
     * Constructor
     *  Allocate the buffer and mark the stack empty.
     *  Parameters: maxSize - maximum number of elements the stack will hold.
     *  Time complexity: O(1).
     */
    Stack(int maxSize) {
        capacity = maxSize;
        topIndex = 0;                 // 0 means the stack is empty.
        data = new int[capacity];
    }

    /*
     * Destructor
     *  Release the heap buffer.
     */
    ~Stack() {
        delete[] data;
    }

    /*
     * push
     *  Place a value on the top of the stack.
     *  Parameters: value - integer to push.
     *  Time complexity: O(1).
     */
    void push(int value) {
        // Reject pushes that would overflow the fixed-capacity array.
        if (topIndex == capacity) {
            std::cout << "push(): stack overflow, ignoring " << value << std::endl;
            return;
        }
        // Write the value at the next free slot, then advance the top.
        data[topIndex] = value;
        topIndex = topIndex + 1;
    }

    /*
     * pop
     *  Remove and return the top element.
     *  Returns: the removed value, or -1 if empty.
     *  Time complexity: O(1).
     */
    int pop() {
        if (isEmpty()) {
            std::cout << "pop(): stack is empty" << std::endl;
            return -1;
        }
        // Move the top index back so it points at the slot we want to read.
        topIndex = topIndex - 1;
        return data[topIndex];
    }

    /*
     * peek
     *  Return the top element without removing it.
     *  Returns: the top value, or -1 if empty.
     *  Time complexity: O(1).
     */
    int peek() {
        if (isEmpty()) {
            std::cout << "peek(): stack is empty" << std::endl;
            return -1;
        }
        // The top element lives one slot below the next-free index.
        return data[topIndex - 1];
    }

    /*
     * isEmpty
     *  Returns true when the stack has no elements.
     *  Time complexity: O(1).
     */
    bool isEmpty() {
        return topIndex == 0;
    }

    /*
     * size
     *  Number of elements currently on the stack.
     *  Time complexity: O(1).
     */
    int size() {
        return topIndex;
    }
};

// --- DEMO ---
int main() {
    Stack stack(5);
    std::cout << "isEmpty? " << (stack.isEmpty() ? "yes" : "no") << std::endl;

    // Push five values; the stack is now full.
    for (int i = 1; i <= 5; i = i + 1) {
        stack.push(i * 11);
        std::cout << "pushed " << (i * 11) << "  size=" << stack.size() << std::endl;
    }

    // A 6th push should report overflow without modifying the stack.
    stack.push(999);

    // peek does not change the size.
    std::cout << "peek = " << stack.peek() << "  size=" << stack.size() << std::endl;

    // Pop everything; should come out in reverse order.
    while (!stack.isEmpty()) {
        std::cout << "pop  = " << stack.pop() << std::endl;
    }

    // pop on empty stack should be reported.
    stack.pop();

    return 0;
}
