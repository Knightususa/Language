#include "../../include/Common/types.h"

token_t *CreateToken(value_t value, int column, int line)
{
    token_t *token = (token_t *)safe_calloc(1, sizeof(token_t));
    if(token == NULL)
        printf(_RED "Can't allocate memory for token\n" _RESET);  

    node_t *node_p = (node_t *)safe_calloc(1, sizeof(node_t)); 
    if(node_p == NULL)
        printf(_RED "Can't allocate memory for node\n" _RESET);  
    token->node_p = node_p;

    token->column = column;
    token->line = line;
    token->next = NULL;
    
    token->node_p->val.type = value.type;
    token->node_p->val.val.raw = value.val.raw;
    token->node_p->parent = NULL;
    token->node_p->left = NULL;
    token->node_p->right = NULL;

    return token;
}

const char *GetLangOpName(lang_operations operation)
{
    switch(operation)
    {
        #define X_MACRO(name, program_form, is_essential) case lang_op_##name: return #program_form;
        LANG_OP_LIST(X_MACRO)
        #undef X_MACRO
        case lang_op_count:
        default:
            printf(_RED "Invalid lang op %i\n" _RESET, operation);
            return NULL;
    }
}

void SetChildren(node_t *parent, node_t *left, node_t *right)
{
    parent->left = left;
    parent->right = right;
    if(left)  left->parent = parent;
    if(right) right->parent = parent;
}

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