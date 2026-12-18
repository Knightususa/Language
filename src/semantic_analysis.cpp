#include "../include/semantic_analysis.h"

#define TOKEN_TYPE  ((*token)->node_p->val.type)
#define MATH_VAL    ((*token)->node_p->val.val.math_op)
#define LANG_VAL    ((*token)->node_p->val.val.lang_op)

node_t *MakeMathOp(math_operations op, node_t *left, node_t *right)
{
    value_t v;
    v.type          = math_op;
    v.val.math_op   = op;
    node_t *node = CreateNode(v);
    SetChildren(node, left, right);
    return node;
}

node_t *GetG(token_t *token)
{
    yaissert(token);

    token_t *cur = token;
    node_t *root = Get_add_sub(&cur);

    if(cur != NULL)
        SyntaxError("Unexpected token after expression");
    return root;
}

node_t *Get_add_sub(token_t **token)
{
    yaissert(token);

    node_t *left = Get_mul_div(token);

    while(*token != NULL
          && TOKEN_TYPE == math_op
          && (MATH_VAL == math_op_add || MATH_VAL == math_op_sub))
    {
        math_operations op = MATH_VAL;
        (*token) = (*token)->next;

        node_t *right = Get_mul_div(token);
        left = MakeMathOp(op, left, right);
    }
    return left;
}

node_t *Get_mul_div(token_t **token)
{
    yaissert(token);

    node_t *left = Get_brkt(token);

    while(*token != NULL
          && TOKEN_TYPE == math_op
          && (MATH_VAL == math_op_mul || MATH_VAL == math_op_div))
    {
        math_operations op = MATH_VAL;
        (*token) = (*token)->next;

        node_t *right = Get_brkt(token);
        left = MakeMathOp(op, left, right);
    }
    return left;
}

node_t *Get_brkt(token_t **token)
{
    yaissert(token);

    if(*token == NULL)
    {
        SyntaxError("Unexpected end of expression (expected brkt)");
        return NULL;
    }

    if(TOKEN_TYPE == math_op && MATH_VAL == math_op_brkt1)
    {
        (*token) = (*token)->next;

        node_t *inner = Get_add_sub(token);

        if(*token == NULL
           || !(TOKEN_TYPE == math_op && MATH_VAL == math_op_brkt2))
        {
            const char *brkt_name = GetMathOpName(math_op_brkt2);
            char error_text[] = "Expected closed bracket ";
            int len = (int)(strlen(error_text) + strlen(brkt_name) + 1);
            char *error_full_text = (char *)safe_calloc(len, sizeof(char));
            snprintf(error_full_text, len, "%s%s", error_text, brkt_name);
            SyntaxError(error_full_text);
            free(error_full_text);
            return NULL;
        }

        (*token) = (*token)->next;
        return inner;
    }

    if(TOKEN_TYPE == num) return Get_number(token);
    if(TOKEN_TYPE == var) return Get_var(token);

    SyntaxError("Expected number, variable or '{'");
    return NULL;
}


node_t *Get_number(token_t **token)
{
    yaissert(token);

    if(*token == NULL || TOKEN_TYPE != num)
    {
        SyntaxError("Expected number");
        return NULL;
    }

    node_t *node = (*token)->node_p;
    (*token) = (*token)->next;
    return node;
}

node_t *Get_var(token_t **token)
{
    yaissert(token);

    if(*token == NULL || TOKEN_TYPE != var)
    {
        SyntaxError("Expected variable");
        return NULL;
    }

    node_t *node = (*token)->node_p;
    (*token) = (*token)->next;
    return node;
}

#undef TOKEN_TYPE
#undef MATH_VAL
#undef LANG_VAL