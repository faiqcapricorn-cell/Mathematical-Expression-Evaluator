#include "expression_tree.h"
#include <iostream>
using namespace std;

TreeNode* createNumberNode(double value)
{
    TreeNode* node = new TreeNode;

    node->value = value;
    node->op = '\0';
    node->isNumber = true;
    node->left = NULL;
    node->right = NULL;

    return node;
}

TreeNode* createOperatorNode(char op)
{
    TreeNode* node = new TreeNode;

    node->value = 0;
    node->op = op;
    node->isNumber = false;
    node->left = NULL;
    node->right = NULL;

    return node;
}

TreeNode* buildExpressionTree(
    const Token postfix[], int count)
{
    TreeNode* stack[100];
    int top = -1;

    for (int i = 0; i < count; i++)
    {
        if (postfix[i].type == NUMBER)
        {
            stack[++top] =
                createNumberNode(postfix[i].value);
        }
        else if (postfix[i].op == '~')
        {
            if (top < 0)
                return NULL;

            TreeNode* node =
                createOperatorNode('~');

            node->right = stack[top--];

            stack[++top] = node;
        }
        else
        {
            if (top < 1)
                return NULL;

            TreeNode* node =
                createOperatorNode(postfix[i].op);

            node->right = stack[top--];
            node->left = stack[top--];

            stack[++top] = node;
        }

        if (top >= 99)
            return NULL;
    }

    if (top != 0)
        return NULL;

    return stack[top];
}

void preorder(TreeNode* root)
{
    if (root == NULL)
        return;

    if (root->isNumber)
        cout << root->value << " ";
    else
        cout << root->op << " ";

    preorder(root->left);
    preorder(root->right);
}

void inorder(TreeNode* root)
{
    if (root == NULL)
        return;

    if (!root->isNumber)
        cout << "(";

    if (root->op == '~')
    {
        cout << "-";
        inorder(root->right);
    }
    else
    {
        inorder(root->left);

        if (root->isNumber)
            cout << root->value;
        else
            cout << " " << root->op << " ";

        inorder(root->right);
    }

    if (!root->isNumber)
        cout << ")";
}

void postorder(TreeNode* root)
{
    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);

    if (root->isNumber)
        cout << root->value << " ";
    else
        cout << root->op << " ";
}

void deleteTree(TreeNode* root)
{
    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);

    delete root;
}
