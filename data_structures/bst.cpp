/*
 * Binary Search Tree (BST)
 *
 * Description: Tree where each node has up to two children. The left subtree
 *              of any node contains only values smaller than the node, and
 *              the right subtree only larger values. This invariant lets us
 *              find/insert/delete in O(h) where h is the tree's height.
 * Use cases:   Ordered maps and sets, range queries, priority structures
 *              when augmented, foundation for self-balancing trees (AVL,
 *              Red-Black) used by std::map.
 * Time complexity (n nodes, h = height):
 *              insert  -> O(h)   average O(log n), worst O(n) if unbalanced
 *              search  -> O(h)
 *              delete  -> O(h)
 *              traversals (in/pre/post order) -> O(n)
 *              findMin / findMax              -> O(h)
 * Space complexity: O(n) for the nodes, O(h) for recursion stack.
 *
 * Interview notes:
 *  - Deletion has three cases: leaf, one child, two children. The classic
 *    two-child trick is to swap the value with the in-order successor
 *    (smallest in the right subtree) and then delete that successor.
 *  - Inserting sorted values produces a degenerate (linked-list) tree.
 *    Be ready to mention AVL / Red-Black to fix this.
 *  - In-order traversal yields the values in sorted order.
 */

#include <iostream>

struct BSTNode {
    int value;
    BSTNode* left;
    BSTNode* right;
};

class BinarySearchTree {
private:
    BSTNode* root;

    /*
     * insertHelper
     *  Recursively walk to the correct null child and attach a new node.
     *  Returns: the (possibly updated) subtree root for the caller to assign.
     *  Time complexity: O(h).
     */
    BSTNode* insertHelper(BSTNode* currentNode, int value) {
        // Found the empty slot; create the new leaf here.
        if (currentNode == 0) {
            BSTNode* newNode = new BSTNode();
            newNode->value = value;
            newNode->left = 0;
            newNode->right = 0;
            return newNode;
        }
        // Smaller values go left; larger values go right; ignore duplicates.
        if (value < currentNode->value) {
            currentNode->left = insertHelper(currentNode->left, value);
        } else if (value > currentNode->value) {
            currentNode->right = insertHelper(currentNode->right, value);
        }
        return currentNode;
    }

    /*
     * findMinNode
     *  Return the leftmost node in a subtree (smallest value).
     *  Time complexity: O(h).
     */
    BSTNode* findMinNode(BSTNode* currentNode) {
        // Keep walking left until there is no left child.
        while (currentNode != 0 && currentNode->left != 0) {
            currentNode = currentNode->left;
        }
        return currentNode;
    }

    /*
     * findMaxNode
     *  Return the rightmost node in a subtree (largest value).
     *  Time complexity: O(h).
     */
    BSTNode* findMaxNode(BSTNode* currentNode) {
        while (currentNode != 0 && currentNode->right != 0) {
            currentNode = currentNode->right;
        }
        return currentNode;
    }

    /*
     * deleteHelper
     *  Recursively remove a node with the given value.
     *  Time complexity: O(h).
     */
    BSTNode* deleteHelper(BSTNode* currentNode, int value) {
        if (currentNode == 0) {
            return 0;          // Value not present; nothing to remove.
        }

        if (value < currentNode->value) {
            currentNode->left = deleteHelper(currentNode->left, value);
        } else if (value > currentNode->value) {
            currentNode->right = deleteHelper(currentNode->right, value);
        } else {
            // Found the node to delete; pick a strategy based on its children.
            if (currentNode->left == 0 && currentNode->right == 0) {
                // Case 1: leaf -> simply free it.
                delete currentNode;
                return 0;
            }
            if (currentNode->left == 0) {
                // Case 2a: only right child -> bypass the node.
                BSTNode* rightChild = currentNode->right;
                delete currentNode;
                return rightChild;
            }
            if (currentNode->right == 0) {
                // Case 2b: only left child -> bypass the node.
                BSTNode* leftChild = currentNode->left;
                delete currentNode;
                return leftChild;
            }
            // Case 3: two children -> replace value with in-order successor,
            // then delete the successor from the right subtree.
            BSTNode* successor = findMinNode(currentNode->right);
            currentNode->value = successor->value;
            currentNode->right = deleteHelper(currentNode->right, successor->value);
        }
        return currentNode;
    }

    /*
     * destroy
     *  Post-order recursive free.
     *  Time complexity: O(n).
     */
    void destroy(BSTNode* currentNode) {
        if (currentNode == 0) {
            return;
        }
        destroy(currentNode->left);
        destroy(currentNode->right);
        delete currentNode;
    }

    /*
     * inorderHelper / preorderHelper / postorderHelper
     *  Print traversals; each is O(n).
     */
    void inorderHelper(BSTNode* currentNode) {
        if (currentNode == 0) {
            return;
        }
        inorderHelper(currentNode->left);   // Left subtree first => sorted order.
        std::cout << currentNode->value << " ";
        inorderHelper(currentNode->right);
    }

    void preorderHelper(BSTNode* currentNode) {
        if (currentNode == 0) {
            return;
        }
        std::cout << currentNode->value << " "; // Visit before descending.
        preorderHelper(currentNode->left);
        preorderHelper(currentNode->right);
    }

    void postorderHelper(BSTNode* currentNode) {
        if (currentNode == 0) {
            return;
        }
        postorderHelper(currentNode->left);
        postorderHelper(currentNode->right);
        std::cout << currentNode->value << " "; // Visit after both subtrees.
    }

public:
    /*
     * Constructor
     *  Time complexity: O(1).
     */
    BinarySearchTree() {
        root = 0;
    }

    /*
     * Destructor
     *  Time complexity: O(n).
     */
    ~BinarySearchTree() {
        destroy(root);
    }

    /*
     * insert / search / remove (named `removeValue` to avoid C `delete` conflicts)
     *  Public wrappers.
     */
    void insert(int value) {
        root = insertHelper(root, value);
    }

    bool search(int value) {
        BSTNode* currentNode = root;
        while (currentNode != 0) {
            if (value == currentNode->value) {
                return true;
            }
            // BST property: prune half the tree on each step.
            if (value < currentNode->value) {
                currentNode = currentNode->left;
            } else {
                currentNode = currentNode->right;
            }
        }
        return false;
    }

    void removeValue(int value) {
        root = deleteHelper(root, value);
    }

    /*
     * findMin
     *  Return the smallest value, or -1 on empty tree.
     */
    int findMin() {
        BSTNode* node = findMinNode(root);
        if (node == 0) {
            return -1;
        }
        return node->value;
    }

    /*
     * findMax
     *  Return the largest value, or -1 on empty tree.
     */
    int findMax() {
        BSTNode* node = findMaxNode(root);
        if (node == 0) {
            return -1;
        }
        return node->value;
    }

    void inorder() {
        inorderHelper(root);
        std::cout << std::endl;
    }
    void preorder() {
        preorderHelper(root);
        std::cout << std::endl;
    }
    void postorder() {
        postorderHelper(root);
        std::cout << std::endl;
    }
};

// --- DEMO ---
int main() {
    BinarySearchTree tree;

    // Insert values; tree shape after these inserts:
    //         50
    //        /  \
    //       30   70
    //      / \   / \
    //     20 40 60 80
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i = i + 1) {
        tree.insert(values[i]);
    }

    std::cout << "inorder  (sorted): ";
    tree.inorder();
    std::cout << "preorder         : ";
    tree.preorder();
    std::cout << "postorder        : ";
    tree.postorder();

    std::cout << "search(40) = " << (tree.search(40) ? "true" : "false") << std::endl;
    std::cout << "search(99) = " << (tree.search(99) ? "true" : "false") << std::endl;
    std::cout << "min = " << tree.findMin() << "  max = " << tree.findMax() << std::endl;

    // Delete a leaf, a single-child node, and a two-child node.
    tree.removeValue(20);  // leaf
    tree.removeValue(70);  // node with two children
    std::cout << "after deletes inorder: ";
    tree.inorder();

    return 0;
}
