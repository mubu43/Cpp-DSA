/*
 * Singly Linked List
 *
 * Description: A chain of nodes where each node holds a value and a pointer
 *              to the next node. The list owns a `head` pointer; the last
 *              node's `next` is null.
 * Use cases:   When you need O(1) insertion/deletion at known positions and
 *              you do not need random access. Building block for stacks,
 *              queues, hash-map chaining, and adjacency lists.
 * Time complexity:
 *              insertFront -> O(1)
 *              insertEnd   -> O(n) (must walk to the tail)
 *              deleteNode  -> O(n) (must find the node first)
 *              search      -> O(n)
 *              reverse     -> O(n)
 *              printList   -> O(n)
 * Space complexity: O(n) for n nodes.
 *
 * Interview notes:
 *  - Drawing the pointer rewiring on paper avoids most off-by-one bugs.
 *  - Reverse with three pointers (prev, current, next) is the classic
 *    in-place algorithm; recognize it on sight.
 *  - Always free deleted nodes; leaks compound quickly in interviews if you
 *    are asked about memory.
 */

#include <iostream>

// Plain struct for the node so we can manipulate its fields directly.
struct Node {
    int value;
    Node* next;
};

class LinkedList {
private:
    Node* head;       // First node, or null if the list is empty.

public:
    /*
     * Constructor
     *  Time complexity: O(1).
     */
    LinkedList() {
        head = 0;     // Empty list.
    }

    /*
     * Destructor
     *  Walk the list and free every node to avoid leaks.
     *  Time complexity: O(n).
     */
    ~LinkedList() {
        Node* currentNode = head;
        while (currentNode != 0) {
            Node* nextNode = currentNode->next;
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
        // Allocate a new node and splice it in before the current head.
        Node* newNode = new Node();
        newNode->value = value;
        newNode->next = head;
        head = newNode;
    }

    /*
     * insertEnd
     *  Append a new value at the tail of the list.
     *  Time complexity: O(n).
     */
    void insertEnd(int value) {
        Node* newNode = new Node();
        newNode->value = value;
        newNode->next = 0;

        // Special case: empty list, the new node becomes the head.
        if (head == 0) {
            head = newNode;
            return;
        }

        // Walk to the last node, whose `next` is null.
        Node* currentNode = head;
        while (currentNode->next != 0) {
            currentNode = currentNode->next;
        }
        // Link the tail forward to the new node.
        currentNode->next = newNode;
    }

    /*
     * deleteNode
     *  Remove the first node whose value matches `value`.
     *  Returns: true if a node was deleted.
     *  Time complexity: O(n).
     */
    bool deleteNode(int value) {
        if (head == 0) {
            return false;
        }

        // Special case: deleting the head; advance head before freeing.
        if (head->value == value) {
            Node* removed = head;
            head = head->next;
            delete removed;
            return true;
        }

        // Walk with a `previous` pointer so we can rewire the link around the match.
        Node* previousNode = head;
        Node* currentNode = head->next;
        while (currentNode != 0) {
            if (currentNode->value == value) {
                previousNode->next = currentNode->next;
                delete currentNode;
                return true;
            }
            previousNode = currentNode;
            currentNode = currentNode->next;
        }
        return false;
    }

    /*
     * search
     *  Return the 0-based index of the first node holding `value`, or -1.
     *  Time complexity: O(n).
     */
    int search(int value) {
        Node* currentNode = head;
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
     *  Reverse the list in place using the three-pointer technique.
     *  Time complexity: O(n), Space: O(1).
     */
    void reverse() {
        Node* previousNode = 0;
        Node* currentNode = head;
        // We rewire each node's `next` to point at the node we just visited.
        while (currentNode != 0) {
            // Capture the next node before overwriting `currentNode->next`.
            Node* nextNode = currentNode->next;
            currentNode->next = previousNode;
            previousNode = currentNode;
            currentNode = nextNode;
        }
        // `previousNode` ends up at the old tail, which is the new head.
        head = previousNode;
    }

    /*
     * printList
     *  Print the list in head -> ... -> NULL form.
     *  Time complexity: O(n).
     */
    void printList() {
        Node* currentNode = head;
        while (currentNode != 0) {
            std::cout << currentNode->value << " -> ";
            currentNode = currentNode->next;
        }
        std::cout << "NULL" << std::endl;
    }
};

// --- DEMO ---
int main() {
    LinkedList list;

    // Build 1 -> 2 -> 3 -> 4.
    list.insertEnd(1);
    list.insertEnd(2);
    list.insertEnd(3);
    list.insertEnd(4);
    std::cout << "after inserts at end: ";
    list.printList();

    // Insert at the front: 0 -> 1 -> 2 -> 3 -> 4.
    list.insertFront(0);
    std::cout << "after insertFront(0): ";
    list.printList();

    // Search for present and absent values.
    std::cout << "search(3) = " << list.search(3) << std::endl;
    std::cout << "search(42) = " << list.search(42) << std::endl;

    // Delete head, middle, tail.
    list.deleteNode(0);
    list.deleteNode(2);
    list.deleteNode(4);
    std::cout << "after deletes: ";
    list.printList();

    // Reverse the remaining list.
    list.reverse();
    std::cout << "after reverse: ";
    list.printList();

    return 0;
}
