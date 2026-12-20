#ifndef TREE_H
#define TREE_H

#include "../Common/types.h"

node_t *CreateNode(value_t value);
void SetChildren(node_t *parent, node_t *left, node_t *right);

#endif