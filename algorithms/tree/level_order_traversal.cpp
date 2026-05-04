/*
 * Level-Order (Breadth-First) Tree Traversal
 *
 * Description: Visit a binary tree's nodes level by level, left to right,
 *              using a queue. The root is at level 0, its children at
 *              level 1, and so on.
 * Use cases:   Pretty-printing trees, finding the shallowest node matching
 *              a property, serializing trees, computing tree height.
 * Time complexity: O(n).
 * Space complexity: O(w), where w is the maximum width of the tree.
 *
 * Interview notes:
 *  - Tracking how many nodes are on each level lets you print one level
 *    per line (the "BFS by level" variant).
 *  - For very wide trees the queue can hold up to n/2 nodes, so the worst-
 *    case space is O(n).
 */

#include <iostream>

struct TreeNode {
    int value;
    TreeNode* left;
    TreeNode* right;
};

// Small bounded queue to avoid pulling in any STL container.
#define MAX_QUEUE_SIZE 256

class TreeNodeQueue {
private:
    TreeNode* data[MAX_QUEUE_SIZE];
    int front;
    int rear;
    int count;

public:
    TreeNodeQueue() {
        front = 0;
        rear = 0;
        count = 0;
    }
    void enqueue(TreeNode* node) {
        data[rear] = node;
        rear = (rear + 1) % MAX_QUEUE_SIZE;
        count = count + 1;
    }
    TreeNode* dequeue() {
        TreeNode* node = data[front];
        front = (front + 1) % MAX_QUEUE_SIZE;
        count = count - 1;
        return node;
    }
    bool isEmpty() {
        return count == 0;
    }
    int size() {
        return count;
    }
};

/*
 * makeNode
 *  Helper that allocates a new node with two null children.
 *  Time complexity: O(1).
 */
TreeNode* makeNode(int value) {
    TreeNode* node = new TreeNode();
    node->value = value;
    node->left = 0;
    node->right = 0;
    return node;
}

/*
 * destroy
 *  Post-order recursive free.
 *  Time complexity: O(n).
 */
void destroy(TreeNode* node) {
    if (node == 0) {
        return;
    }
    destroy(node->left);
    destroy(node->right);
    delete node;
}

/*
 * levelOrderTraversal
 *  Print the tree level by level; each level on its own line.
 *  Time complexity: O(n), Space: O(w).
 */
void levelOrderTraversal(TreeNode* root) {
    if (root == 0) {
        std::cout << "(empty tree)" << std::endl;
        return;
    }

    TreeNodeQueue queue;
    queue.enqueue(root);

    int level = 0;
    while (!queue.isEmpty()) {
        // Capture the size *before* enqueueing children so we know exactly
        // how many nodes belong to the current level.
        int nodesOnThisLevel = queue.size();
        std::cout << "level " << level << ": ";
        for (int i = 0; i < nodesOnThisLevel; i = i + 1) {
            TreeNode* currentNode = queue.dequeue();
            std::cout << currentNode->value << " ";
            if (currentNode->left != 0) {
                queue.enqueue(currentNode->left);
            }
            if (currentNode->right != 0) {
                queue.enqueue(currentNode->right);
            }
        }
        std::cout << std::endl;
        level = level + 1;
    }
}

// --- DEMO ---
int main() {
    //         1
    //        / \
    //       2   3
    //      / \   \
    //     4   5   6
    TreeNode* root = makeNode(1);
    root->left = makeNode(2);
    root->right = makeNode(3);
    root->left->left = makeNode(4);
    root->left->right = makeNode(5);
    root->right->right = makeNode(6);

    levelOrderTraversal(root);

    destroy(root);
    return 0;
}
