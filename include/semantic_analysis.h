#ifndef SEMANTIC_ANALYSIS_H
#define SEMANTIC_ANALYSIS_H

#include "./tokenizer.h"
#include "./tree.h"

node_t *MakeMathOp(math_operations op, node_t *left, node_t *right);

node_t *GetG(token_t *token);
node_t *Get_add_sub(token_t **token);
node_t *Get_mul_div(token_t **token);
node_t *Get_brkt   (token_t **token);
node_t *Get_number (token_t **token);
node_t *Get_var    (token_t **token);

#endif