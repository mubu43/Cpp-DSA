/*
 * Doubly Linked List
 *
 * Description: Like a singly linked list but each node also holds a `prev`
 *              pointer back to its predecessor, so we can walk in both
 *              directions and delete a known node in O(1).
 * Use cases:   LRU caches, browser history, deque implementations, anywhere
 *              we need O(1) removal given a node pointer.
 * Time complexity:
 *              insertFront -> O(1)
 *              insertEnd   -> O(1) when we keep a tail pointer
 *              insertAfter -> O(n) (must locate the target value first)
 *              deleteNode  -> O(n) (must locate the target value first)
 *              search      -> O(n)
 *              reverse     -> O(n)
 *              printList   -> O(n)
 * Space complexity: O(n).
 *
 * Interview notes:
 *  - The trick is to update *all four* affected pointers (the new node's
 *    prev/next plus the neighbors' next/prev) every time you splice.
 *  - Keeping a tail pointer turns insertEnd into O(1).
 *  - Reversing a doubly linked list amounts to swapping prev/next on every
 *    node and then swapping head/tail.
 */

#include <iostream>

struct DNode {
    int value;
    DNode* prev;
    DNode* next;
};

class DoublyLinkedList {
private:
    DNode* head;
    DNode* tail;

public:
    /*
     * Constructor
     *  Time complexity: O(1).
     */
    DoublyLinkedList() {
        head = 0;
        tail = 0;
    }

    /*
     * Destructor
     *  Free every node.
     *  Time complexity: O(n).
     */
    ~DoublyLinkedList() {
        DNode* currentNode = head;
        while (currentNode != 0) {
            DNode* nextNode = currentNode->next;
            delete currentNode;
            currentNode = nextNode;
        }
    }

    /*
     * insertFront
     *  Push a new value to the front of the list.
     *  Time complexity: O(1).
     */
    void insertFront(int value) {
        DNode* newNode = new DNode();
        newNode->value = value;
        newNode->prev = 0;
        newNode->next = head;

        // If the list was empty, the new node is also the tail.
        if (head == 0) {
            tail = newNode;
        } else {
            // Otherwise, the old head's prev must point back at the new node.
            head->prev = newNode;
        }
        head = newNode;
    }

    /*
     * insertEnd
     *  Append a new value at the tail.
     *  Time complexity: O(1).
     */
    void insertEnd(int value) {
        DNode* newNode = new DNode();
        newNode->value = value;
        newNode->prev = tail;
        newNode->next = 0;

        if (tail == 0) {
            // Empty list: the new node is both head and tail.
            head = newNode;
        } else {
            tail->next = newNode;
        }
        tail = newNode;
    }

    /*
     * insertAfter
     *  Insert `value` directly after the first node holding `targetValue`.
     *  Returns: true if the target was found and the insert happened.
     *  Time complexity: O(n).
     */
    bool insertAfter(int targetValue, int value) {
        // Walk forward until we find the target node.
        DNode* currentNode = head;
        while (currentNode != 0 && currentNode->value != targetValue) {
            currentNode = currentNode->next;
        }
        if (currentNode == 0) {
            return false;
        }

        // Build the new node with both pointers wired into the chain.
        DNode* newNode = new DNode();
        newNode->value = value;
        newNode->prev = currentNode;
        newNode->next = currentNode->next;

        if (currentNode->next == 0) {
            // Inserting after the tail: the new node becomes the tail.
            tail = newNode;
        } else {
            currentNode->next->prev = newNode;
        }
        currentNode->next = newNode;
        return true;
    }

    /*
     * deleteNode
     *  Delete the first node whose value matches.
     *  Returns: true if something was deleted.
     *  Time complexity: O(n).
     */
    bool deleteNode(int value) {
        DNode* currentNode = head;
        // Locate the node to remove.
        while (currentNode != 0 && currentNode->value != value) {
            currentNode = currentNode->next;
        }
        if (currentNode == 0) {
            return false;
        }

        // Rewire the previous neighbor (or head) to skip the node.
        if (currentNode->prev == 0) {
            head = currentNode->next;
        } else {
            currentNode->prev->next = currentNode->next;
        }
        // Rewire the next neighbor (or tail) to skip the node.
        if (currentNode->next == 0) {
            tail = currentNode->prev;
        } else {
            currentNode->next->prev = currentNode->prev;
        }
        delete currentNode;
        return true;
    }

    /*
     * search
     *  Return the index of the first node holding `value`, or -1.
     *  Time complexity: O(n).
     */
    int search(int value) {
        DNode* currentNode = head;
        int index = 0;
        while (currentNode != 0) {
            if (currentNode->value == value) {
                return index;
            }
            currentNode = currentNode->next;
            index = index + 1;
        }
        return -1;
    }

    /*
     * reverse
     *  Reverse the list by swapping prev/next on every node, then swapping
     *  head and tail.
     *  Time complexity: O(n), Space: O(1).
     */
    void reverse() {
        DNode* currentNode = head;
        while (currentNode != 0) {
            // Swap the two pointers; the next node to visit is the *old* prev.
            DNode* originalNext = currentNode->next;
            currentNode->next = currentNode->prev;
            currentNode->prev = originalNext;
            currentNode = originalNext;
        }
        // The old tail is the new head, and vice versa.
        DNode* originalHead = head;
        head = tail;
        tail = originalHead;
    }

    /*
     * printForward
     *  Print head -> ... -> NULL.
     *  Time complexity: O(n).
     */
    void printForward() {
        DNode* currentNode = head;
        std::cout << "NULL <- ";
        while (currentNode != 0) {
            std::cout << currentNode->value;
            if (currentNode->next != 0) {
                std::cout << " <-> ";
            }
            currentNode = currentNode->next;
        }
        std::cout << " -> NULL" << std::endl;
    }
};

// --- DEMO ---
int main() {
    DoublyLinkedList list;

    // Build 1 <-> 2 <-> 3.
    list.insertEnd(1);
    list.insertEnd(2);
    list.insertEnd(3);
    std::cout << "after inserts: ";
    list.printForward();

    // 0 <-> 1 <-> 2 <-> 3.
    list.insertFront(0);
    std::cout << "after insertFront(0): ";
    list.printForward();

    // 0 <-> 1 <-> 99 <-> 2 <-> 3.
    list.insertAfter(1, 99);
    std::cout << "after insertAfter(1, 99): ";
    list.printForward();

    // Delete head, middle, then a missing value.
    list.deleteNode(0);
    list.deleteNode(99);
    std::cout << "deleteNode(missing) -> "
              << (list.deleteNode(123) ? "true" : "false") << std::endl;
    std::cout << "after deletes: ";
    list.printForward();

    std::cout << "search(3) = " << list.search(3) << std::endl;

    list.reverse();
    std::cout << "after reverse: ";
    list.printForward();

    return 0;
}
