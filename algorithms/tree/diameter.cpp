/*
 * Diameter of a Binary Tree
 *
 * Description: The diameter is the number of edges on the longest path
 *              between any two nodes in the tree. The path may or may not
 *              pass through the root. Standard trick: at each node, the
 *              "candidate diameter through this node" is leftHeight +
 *              rightHeight; the answer is the max over all nodes.
 * Use cases:   Network design (longest two-host distance), tree diameter
 *              shows up directly in many graph problems.
 * Time complexity: O(n) using the combined-height technique.
 * Space complexity: O(h) recursion depth.
 *
 * Interview notes:
 *  - The naive "compute height at every node" approach is O(n^2). The fix
 *    is to compute height once (post-order) and update a running max
 *    diameter on the way back up.
 *  - Watch the convention: edges vs nodes again. This file counts edges.
 *  - This is the same recursion shape as "max path sum" — recognize it.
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

int maxOfTwo(int firstValue, int secondValue) {
    if (firstValue > secondValue) {
        return firstValue;
    }
    return secondValue;
}

// Track the best diameter seen so far across the whole DFS.
static int bestDiameter = 0;

/*
 * heightAndUpdateDiameter
 *  Returns the height (in edges) of `node`'s subtree while also updating
 *  `bestDiameter` with the longest path that passes through `node`.
 *  Time complexity: O(n) total over the whole tree.
 */
int heightAndUpdateDiameter(TreeNode* node) {
    if (node == 0) {
        return -1;          // Empty subtree contributes -1 (so a leaf returns 0).
    }
    int leftHeight = heightAndUpdateDiameter(node->left);
    int rightHeight = heightAndUpdateDiameter(node->right);

    // Path through this node uses leftHeight + rightHeight + 2 edges:
    // the edge down to the left subtree, plus the edge down to the right.
    // (Add 2 because both heights are measured in edges below this node.)
    int diameterThroughThisNode = (leftHeight + 1) + (rightHeight + 1);
    if (diameterThroughThisNode > bestDiameter) {
        bestDiameter = diameterThroughThisNode;
    }

    return 1 + maxOfTwo(leftHeight, rightHeight);
}

/*
 * diameter
 *  Public driver.
 *  Time complexity: O(n).
 */
int diameter(TreeNode* root) {
    bestDiameter = 0;       // Reset for repeated calls in the demo.
    heightAndUpdateDiameter(root);
    return bestDiameter;
}

// --- DEMO ---
int main() {
    //          1
    //         / \
    //        2   3
    //       / \
    //      4   5
    //     /     \
    //    6       7
    // Longest path: 6 - 4 - 2 - 5 - 7  (4 edges).
    TreeNode* root = makeNode(1);
    root->left = makeNode(2);
    root->right = makeNode(3);
    root->left->left = makeNode(4);
    root->left->right = makeNode(5);
    root->left->left->left = makeNode(6);
    root->left->right->right = makeNode(7);

    std::cout << "diameter (edges): " << diameter(root) << std::endl;

    destroy(root);
    return 0;
}
