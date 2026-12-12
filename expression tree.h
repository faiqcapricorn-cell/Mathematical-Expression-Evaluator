#ifndef EXPRESSION_TREE_H
#define EXPRESSION_TREE_H

#include "stacks_token_helpers.h"

struct TreeNode
{
    double value;
    char op;
    bool isNumber;

    TreeNode* left;
    TreeNode* right;
};

TreeNode* buildExpressionTree(
    const Token postfix[], int count);

void preorder(TreeNode* root);
void inorder(TreeNode* root);
void postorder(TreeNode* root);

void deleteTree(TreeNode* root);

#endif
