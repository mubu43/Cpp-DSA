/*
 * Lowest Common Ancestor (LCA) in a Binary Tree
 *
 * Description: Given two nodes p and q in a binary tree, find the deepest
 *              node that has both p and q as descendants (a node is a
 *              descendant of itself).
 * Use cases:   Inheritance / type hierarchies, version control merge bases,
 *              shortest path between two nodes (path goes through LCA),
 *              taxonomy / classification queries.
 * Time complexity: O(n).
 * Space complexity: O(h) recursion depth.
 *
 * Interview notes:
 *  - For *binary search trees* there is a faster O(h) variant that exploits
 *    the BST property: walk from the root, going left/right based on values.
 *  - The classic recursive trick: if the left subtree returns non-null *and*
 *    the right subtree returns non-null, the current node is the LCA.
 *  - Make sure your spec actually allows a node to be its own ancestor;
 *    most do, but some interview problems explicitly forbid it.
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
 * findLowestCommonAncestor
 *  Return the LCA of nodes with values `firstValue` and `secondValue`,
 *  or null if either is missing.
 *  Time complexity: O(n).
 */
TreeNode* findLowestCommonAncestor(TreeNode* node, int firstValue, int secondValue) {
    // Base cases: ran off the tree, or this node matches one of the targets.
    if (node == 0) {
        return 0;
    }
    if (node->value == firstValue || node->value == secondValue) {
        // A node is an ancestor of itself; bubble it up.
        return node;
    }

    // Search both subtrees for either of the two values.
    TreeNode* leftResult = findLowestCommonAncestor(node->left, firstValue, secondValue);
    TreeNode* rightResult = findLowestCommonAncestor(node->right, firstValue, secondValue);

    // If both halves returned something, this node is the split point => LCA.
    if (leftResult != 0 && rightResult != 0) {
        return node;
    }
    // Otherwise, return whichever side found something (or null).
    if (leftResult != 0) {
        return leftResult;
    }
    return rightResult;
}

// --- DEMO ---
int main() {
    //          3
    //         / \
    //        5   1
    //       / \  / \
    //      6   2 0  8
    //         / \
    //        7   4
    TreeNode* root = makeNode(3);
    root->left = makeNode(5);
    root->right = makeNode(1);
    root->left->left = makeNode(6);
    root->left->right = makeNode(2);
    root->right->left = makeNode(0);
    root->right->right = makeNode(8);
    root->left->right->left = makeNode(7);
    root->left->right->right = makeNode(4);

    TreeNode* lca1 = findLowestCommonAncestor(root, 5, 1);
    TreeNode* lca2 = findLowestCommonAncestor(root, 5, 4);
    TreeNode* lca3 = findLowestCommonAncestor(root, 7, 8);

    std::cout << "LCA(5, 1) = " << (lca1 ? lca1->value : -1) << std::endl;
    std::cout << "LCA(5, 4) = " << (lca2 ? lca2->value : -1) << std::endl;
    std::cout << "LCA(7, 8) = " << (lca3 ? lca3->value : -1) << std::endl;

    destroy(root);
    return 0;
}
