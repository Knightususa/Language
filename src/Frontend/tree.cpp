#include "../../include/Frontend/tree.h"


node_t *CreateNode(value_t value)
{
    node_t *node = (node_t *)safe_calloc(1, sizeof(node_t));
    if(node == NULL)
    {
        printf(_RED "Can't allocate memory for node\n" _RESET);
        return NULL;
    }
    node->val = value;
    node->parent = NULL;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void SetChildren(node_t *parent, node_t *left, node_t *right)
{
    parent->left = left;
    parent->right = right;
    if(left)  left->parent = parent;
    if(right) right->parent = parent;
}