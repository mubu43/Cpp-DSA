/*
 * Check if a Binary Tree is Balanced
 *
 * Description: A binary tree is height-balanced when, for every node, the
 *              heights of its left and right subtrees differ by at most 1.
 *              The naive recursion recomputes heights repeatedly (O(n^2));
 *              the trick below combines height + balance into one pass.
 * Use cases:   Validating AVL invariants, choosing whether to rebalance,
 *              guaranteeing O(log n) operations on tree-backed structures.
 * Time complexity: O(n) (one DFS).
 * Space complexity: O(h) recursion depth.
 *
 * Interview notes:
 *  - Use a sentinel return value (e.g., -1) from the height helper to mean
 *    "found imbalance somewhere below"; that lets you short-circuit.
 *  - Be precise: "balanced" usually means height-balanced *for every node*,
 *    not only for the root.
 */

#include <iostream>

struct TreeNode {
    int value;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* makeNode(int value) {
    TreeNode* node = new TreeNode();
    node->value = value;
    node->left = 0;
    node->right = 0;
    return node;
}

void destroy(TreeNode* node) {
    if (node == 0) {
        return;
    }
    destroy(node->left);
    destroy(node->right);
    delete node;
}

/*
 * absoluteValue
 *  Helper without templates.
 *  Time complexity: O(1).
 */
int absoluteValue(int value) {
    if (value < 0) {
        return -value;
    }
    return value;
}

/*
 * maxOfTwo
 *  Time complexity: O(1).
 */
int maxOfTwo(int firstValue, int secondValue) {
    if (firstValue > secondValue) {
        return firstValue;
    }
    return secondValue;
}

// Sentinel returned by heightOrUnbalanced to mean "subtree is unbalanced".
const int UNBALANCED_FLAG = -1;

/*
 * heightOrUnbalanced
 *  Compute height in nodes, but return UNBALANCED_FLAG as soon as we know
 *  the subtree has an imbalance anywhere inside it.
 *  Time complexity: O(n) over the whole tree.
 */
int heightOrUnbalanced(TreeNode* node) {
    if (node == 0) {
        return 0;        // Empty subtree -> height 0 (in nodes).
    }

    int leftHeight = heightOrUnbalanced(node->left);
    if (leftHeight == UNBALANCED_FLAG) {
        return UNBALANCED_FLAG;        // Short-circuit propagation.
    }
    int rightHeight = heightOrUnbalanced(node->right);
    if (rightHeight == UNBALANCED_FLAG) {
        return UNBALANCED_FLAG;
    }

    // The classic balance condition: heights may differ by at most 1.
    if (absoluteValue(leftHeight - rightHeight) > 1) {
        return UNBALANCED_FLAG;
    }
    return 1 + maxOfTwo(leftHeight, rightHeight);
}

/*
 * isBalanced
 *  Public wrapper.
 *  Time complexity: O(n).
 */
bool isBalanced(TreeNode* root) {
    return heightOrUnbalanced(root) != UNBALANCED_FLAG;
}

// --- DEMO ---
int main() {
    // Balanced tree:
    //        1
    //       / \
    //      2   3
    //     /
    //    4
    TreeNode* balancedRoot = makeNode(1);
    balancedRoot->left = makeNode(2);
    balancedRoot->right = makeNode(3);
    balancedRoot->left->left = makeNode(4);
    std::cout << "tree 1 isBalanced = "
              << (isBalanced(balancedRoot) ? "true" : "false") << std::endl;

    // Unbalanced tree (left chain of length 3):
    //        1
    //       /
    //      2
    //     /
    //    3
    //   /
    //  4
    TreeNode* unbalancedRoot = makeNode(1);
    unbalancedRoot->left = makeNode(2);
    unbalancedRoot->left->left = makeNode(3);
    unbalancedRoot->left->left->left = makeNode(4);
    std::cout << "tree 2 isBalanced = "
              << (isBalanced(unbalancedRoot) ? "true" : "false") << std::endl;

    destroy(balancedRoot);
    destroy(unbalancedRoot);
    return 0;
}
