#include "../include/semantic_analysis.h"

#define TOKEN_TYPE      ((*token)->node_p->val.type)
#define MATH_VAL        ((*token)->node_p->val.val.math_op)
#define LANG_VAL        ((*token)->node_p->val.val.lang_op)
#define NEXT_T          (*token) = (*token)->next
//TODO капипаст
#define MK_DUMP_MATH_ERROR(op, text1, text2)    char *error_text = MkErrorWithOp(GetMathOpName(op), text1, text2);\
                                                SyntaxError(error_text, (*token));\
                                                free(error_text);

#define MK_DUMP_LANG_ERROR(op, text1, text2)    char *error_text = MkErrorWithOp(GetLangOpName(op), text1, text2);\
                                                SyntaxError(error_text, (*token));\
                                                free(error_text);

node_t *MakeLangOp(lang_operations op, node_t *left, node_t *right)
{
    value_t v;
    v.type          = lang_op;
    v.val.lang_op   = op;
    node_t *node = CreateNode(v);
    SetChildren(node, left, right);
    return node;
}

node_t *MakeMathOp(math_operations op, node_t *left, node_t *right)
{
    value_t v;
    v.type          = math_op;
    v.val.math_op   = op;
    node_t *node = CreateNode(v);
    SetChildren(node, left, right);
    return node;
}

node_t *GetG(token_t *token_in)
{
    yaissert(token_in);

    token_t *cur = token_in;
    node_t *root = Get_commands(&cur);

    if(cur != NULL)
    {
        value_type token_type = cur->node_p->val.type;
        const char *token_name = NULL;

        switch(token_type)
        {
            case lang_op: token_name = GetLangOpName(cur->node_p->val.val.lang_op); break;
            case math_op: token_name = GetMathOpName(cur->node_p->val.val.math_op); break;
            case var:     token_name = cur->node_p->val.val.var;                    break;
            case num:     token_name = "num";                                       break;
            default:      token_name = "unknown type";                              break;
        }
        char *error_full_text = MkErrorWithOp(token_name, "Unexpected token \"", "\" after expretion");
        SyntaxError(error_full_text, cur);
        free(error_full_text);
    }
    return root;
}

node_t *Get_commands(token_t **token) //TODO где const назуй!!!!!
{
    yaissert(token);

    node_t *left = Get_command(token);
    if(left == NULL) return NULL;

    while((*token) != NULL
          && TOKEN_TYPE == lang_op)
    {
        lang_operations op = LANG_VAL;
        NEXT_T;
        node_t *right = Get_command(token);
        
        left = MakeLangOp(op, left, right);
    }
    return left;
}

node_t *Get_command(token_t **token)
{
    yaissert(token);

    if(TOKEN_TYPE == lang_op) //TODO свюитч
    {
             if(LANG_VAL == lang_op_if)
        {
            NEXT_T;
            node_t *node = GetIf(token);
            return node;
        }
        else if(LANG_VAL == lang_op_while)
        {
            NEXT_T;
            node_t *node = GetWhile(token);
            return node;
        }
        else if(LANG_VAL == lang_op_init)
        {
            NEXT_T;
            node_t *node = GetInit(token);
            return node;
        }
        else
            return NULL;
    }
    else
    {
        node_t *node = Get_add_sub(token);
        return node;
    }
}

node_t *GetIf(token_t **token)
{
    yaissert(token);

    //TODO вотахел
    
    if((*token) != NULL && TOKEN_TYPE == math_op && MATH_VAL == math_op_brkt1)
    {
        NEXT_T;
        node_t *left = GetLessMoreEq(token);
        if(*token != NULL && TOKEN_TYPE == math_op && MATH_VAL == math_op_brkt2)
        {
            NEXT_T;
            if((*token) != NULL && TOKEN_TYPE == math_op && MATH_VAL == math_op_brkt1)
            {
                NEXT_T;
                node_t *right = Get_command(token);
                if(*token != NULL && TOKEN_TYPE == math_op && MATH_VAL == math_op_brkt2)
                {
                    NEXT_T;
                    node_t *inner = MakeLangOp(lang_op_if, left, right);
                    return inner;
                }
                else
                {
                    MK_DUMP_MATH_ERROR(math_op_brkt2, "Expected \"", "\" for end if body");
                    return NULL;
                }
            }
            else
            {
                MK_DUMP_MATH_ERROR(math_op_brkt1, "Expected \"", "\" for if body");
                return NULL;
            }
        }
        else
        {
            MK_DUMP_MATH_ERROR(math_op_brkt2, "Expected \"", "\" for end if condition");
            return NULL;
        }
    }
    else
    {
        MK_DUMP_MATH_ERROR(math_op_brkt1, "Expected \"", "\" for if conditions");
        return NULL;
    }
}

node_t *GetWhile(token_t **token)
{
    yaissert(token);

    if((*token) != NULL && TOKEN_TYPE == math_op && MATH_VAL == math_op_brkt1)
    {
        NEXT_T;
        node_t *left = GetLessMoreEq(token);
        if(*token != NULL && TOKEN_TYPE == math_op && MATH_VAL == math_op_brkt2)
        {
            NEXT_T;
            if((*token) != NULL && TOKEN_TYPE == math_op && MATH_VAL == math_op_brkt1)
            {
                NEXT_T;
                node_t *right = Get_command(token);
                if(*token != NULL && TOKEN_TYPE == math_op && MATH_VAL == math_op_brkt2)
                {
                    NEXT_T;
                    node_t *inner = MakeLangOp(lang_op_while, left, right);
                    return inner;
                }
                else
                {
                    MK_DUMP_MATH_ERROR(math_op_brkt2, "Expected \"", "\" for end while body");
                    return NULL;
                }
            }
            else
            {
                MK_DUMP_MATH_ERROR(math_op_brkt1, "Expected \"", "\" for while body");
                return NULL;
            }
        }
        else
        {
            MK_DUMP_MATH_ERROR(math_op_brkt2, "Expected \"", "\" for end while condition");
            return NULL;
        }
    }
    else
    {
        MK_DUMP_MATH_ERROR(math_op_brkt1, "Expected \"", "\" for while conditions");
        return NULL;
    }
}

node_t *GetInit(token_t **token)
{
    yaissert(token);

    if((*token) != NULL && TOKEN_TYPE == var)
    {
        node_t *left = (*token)->node_p;
        NEXT_T;
        if((*token) != NULL && TOKEN_TYPE == lang_op && LANG_VAL == lang_op_assign)
        {
            NEXT_T;
            node_t *right = Get_add_sub(token);
            node_t *node = MakeLangOp(lang_op_init, left, right);
            return node;
        }
        else
        {
            MK_DUMP_LANG_ERROR(lang_op_assign, "Expected \"", "\" for assignment var but not found");
            return NULL;
        }
    }
    else
    {
        SyntaxError("Expected var name but not found", (*token));
        return NULL;
    }
}

node_t *GetLessMoreEq(token_t **token)
{
    yaissert(token);

    node_t *left = Get_add_sub(token);
    if(left == NULL) return NULL;

    while(*token != NULL 
          && (TOKEN_TYPE == math_op)
          && (MATH_VAL == math_op_equal
          || MATH_VAL == math_op_less_eq || MATH_VAL == math_op_more_eq 
          || MATH_VAL == math_op_less    || MATH_VAL == math_op_more))
    {
        math_operations op = MATH_VAL;
        NEXT_T;

        node_t *right = Get_add_sub(token);
        left = MakeMathOp(op, left, right);
    }
    return left;
}

node_t *Get_add_sub(token_t **token)
{
    yaissert(token);

    node_t *left = Get_mul_div(token);
    if(left == NULL) return NULL;

    while(*token != NULL
          && TOKEN_TYPE == math_op
          && (MATH_VAL == math_op_add || MATH_VAL == math_op_sub))
    {
        math_operations op = MATH_VAL;
        NEXT_T;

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
        NEXT_T;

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
        SyntaxError("Unexpected end of expression");
        return NULL;
    }

    if(TOKEN_TYPE == math_op && MATH_VAL == math_op_brkt1)
    {
        NEXT_T;

        node_t *inner = Get_add_sub(token);
        if(*token == NULL
           || !(TOKEN_TYPE == math_op && MATH_VAL == math_op_brkt2))
        {
            MK_DUMP_MATH_ERROR(math_op_brkt2, "Expected \"", "\" but not found");
            return NULL;
        }

        NEXT_T;
        return inner;
    }

    if(TOKEN_TYPE == num) return Get_number(token);
    if(TOKEN_TYPE == var) return Get_var(token);

    MK_DUMP_MATH_ERROR(math_op_brkt1, "Expected number, variable or \"", "\" but not found");
    return NULL;
}

node_t *Get_number(token_t **token)
{
    yaissert(token);

    if(*token == NULL || TOKEN_TYPE != num)
    {
        SyntaxError("Expected number", (*token));
        return NULL;
    }

    node_t *node = (*token)->node_p;
    NEXT_T;
    return node;
}

node_t *Get_var(token_t **token)
{
    yaissert(token);

    if(*token == NULL || TOKEN_TYPE != var)
    {
        SyntaxError("Expected variable", (*token));
        return NULL;
    }

    node_t *node = (*token)->node_p;
    NEXT_T;
    return node;
}

char *MkErrorWithOp(const char *op_name, const char *text_before_op, const char *text_after_op)
{
    yaissert(op_name);

    int len_before = 0;
    int len_after = 0;

    if(text_before_op != NULL)
        len_before = (int)strlen(text_before_op);

    if(text_after_op != NULL)
        len_after = (int)strlen(text_after_op);

    int len = (int)(len_before + strlen(op_name) + len_after + 1);
    char *error_full_text = (char *)safe_calloc(len, sizeof(char));

    if(text_before_op != NULL)
    {
        if(text_after_op != NULL)
            snprintf(error_full_text, len, "%s%s%s", text_before_op, op_name, text_after_op);
        else
            snprintf(error_full_text, len, "%s%s", text_before_op, op_name);
    }
    else
    {
        if(text_after_op != NULL)
            snprintf(error_full_text, len, "%s%s", op_name, text_after_op);
        else
            snprintf(error_full_text, len, "%s", op_name);
    }

    return error_full_text;
}

#undef MK_DUMP_MATH_ERROR
#undef MK_DUMP_LANG_ERROR
#undef NEXT_T
#undef TOKEN_TYPE
#undef MATH_VAL
#undef LANG_VAL