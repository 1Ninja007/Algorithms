#include <bits/stdc++.h>
// Definition for a binary tree node.
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};


class Solution {
public:
    int maxSum = INT_MIN;

    int maxPathSum(TreeNode* root) {
        dfsSum(root);

        return maxSum;
    }

private:
    int dfsSum(TreeNode* node) {
        if(node == nullptr) {
            return 0;
        }

        int leftSum = std::max(0, dfsSum(node->left));
        int rightSum = std::max(0, dfsSum(node->right));

        maxSum = std::max(maxSum, leftSum + rightSum + node->val);

        return node->val + std::max(leftSum, rightSum);
    }
};