/*
 * Tree Height
 *
 * Description: The height of a binary tree is the number of edges on the
 *              longest path from the root down to any leaf. Equivalently,
 *              the number of levels minus one. By convention an empty tree
 *              has height -1 and a single-node tree has height 0.
 * Use cases:   Balance checks (AVL/Red-Black), recursion depth bounds,
 *              tree-sizing in serialization formats.
 * Time complexity: O(n).
 * Space complexity: O(h) recursion depth.
 *
 * Interview notes:
 *  - Pay attention to the convention: edges vs nodes. Some books use
 *    "height in nodes" so a single node has height 1.
 *  - The recursive formulation is concise: 1 + max(heightLeft, heightRight),
 *    using -1 as the base case for null subtrees.
 */

#include <iostream>

struct TreeNode {
    int value;
    TreeNode* left;
    TreeNode* right;
};

/*
 * makeNode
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
 *  Post-order free.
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
 * maxOfTwo
 *  Inline-style helper without templates.
 *  Time complexity: O(1).
 */
int maxOfTwo(int firstValue, int secondValue) {
    if (firstValue > secondValue) {
        return firstValue;
    }
    return secondValue;
}

/*
 * height
 *  Compute height (in edges). Empty tree returns -1.
 *  Time complexity: O(n).
 */
int height(TreeNode* node) {
    if (node == 0) {
        // Convention: an empty subtree contributes -1 so that a leaf computes
        // 1 + max(-1, -1) = 0.
        return -1;
    }
    int leftHeight = height(node->left);
    int rightHeight = height(node->right);
    return 1 + maxOfTwo(leftHeight, rightHeight);
}

// --- DEMO ---
int main() {
    //          1
    //         / \
    //        2   3
    //       /
    //      4
    //     /
    //    5
    TreeNode* root = makeNode(1);
    root->left = makeNode(2);
    root->right = makeNode(3);
    root->left->left = makeNode(4);
    root->left->left->left = makeNode(5);

    std::cout << "height (in edges): " << height(root) << std::endl;
    std::cout << "height of empty tree: " << height(0) << std::endl;

    destroy(root);
    return 0;
}
