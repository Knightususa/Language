#include "../include/semantic_analysis.h"

#define TOKEN_TYPE      ((*token)->node_p->val.type)
#define LANG_VAL        ((*token)->node_p->val.val.lang_op)
#define LANG_VAL        ((*token)->node_p->val.val.lang_op)
#define NEXT_T          (*token) = (*token)->next

#define CHECK_TOKEN(op, text1, text2)\
if(!((*token) != NULL && TOKEN_TYPE == lang_op && LANG_VAL == op))\
{\
    Mk_dump_lang_error((op), (*token), (text1), (text2));\
    return NULL;\
}
//TODO капипаст

node_t *MakeLangOp(lang_operations op, node_t *left, node_t *right)
{
    value_t v;
    v.type          = lang_op;
    v.val.lang_op   = op;
    node_t *node_p = CreateNode(v);
    SetChildren(node_p, left, right);
    return node_p;
}

node_t *GetG(token_t * const token_in)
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

node_t *Get_commands(token_t ** const token) //TODO где const назуй!!!!!
{
    yaissert(token);

    node_t *left = Get_command(token);
    if(left == NULL) return NULL;

    while((*token) != NULL
          && TOKEN_TYPE == lang_op && LANG_VAL != lang_op_brkt2)
    {
        lang_operations op = LANG_VAL;
        node_t *right = Get_command(token);
        left = MakeLangOp(op, left, right);
    }
    return left;
}

node_t *Get_command(token_t ** const token)
{
    yaissert(token);

    // $((*token)->node_p->val.type);
    // $(GetLangOpName((*token)->node_p->val.val.lang_op));
    if(TOKEN_TYPE == lang_op) //TODO свюитч
    {
        switch(LANG_VAL)
        {
            case lang_op_if:
                {
                NEXT_T;
                node_t *node_p = GetIf(token);
                return node_p;
                }

            case lang_op_while:
                {
                NEXT_T;
                node_t *node_p = GetWhile(token);
                return node_p;
                }

            case lang_op_init:
                {
                NEXT_T;
                node_t *node_p = GetInit(token);
                return node_p;
                }

            default:
                return NULL;
        }
    }
    else
        return NULL;
}

node_t *GetIf(token_t ** const token)
{
    yaissert(token);

    //TODO вотахел
    CHECK_TOKEN(lang_op_brkt1, "Expected \"", "\" for if conditions, but not found");
    NEXT_T;
    node_t *left = GetLessMoreEq(token);

    CHECK_TOKEN(lang_op_brkt2, "Expected \"", "\" for end if conditions, but not found");
    NEXT_T;

    CHECK_TOKEN(lang_op_brkt1, "Expected \"", "\" for if body, but not found");
    NEXT_T;
    node_t *right = Get_commands(token);

    CHECK_TOKEN(lang_op_brkt2, "Expected \"", "\" for end if body, but not found");
    NEXT_T;
    node_t *inner = MakeLangOp(lang_op_if, left, right);
    return inner;
}

node_t *GetWhile(token_t ** const token)
{
    yaissert(token);

    CHECK_TOKEN(lang_op_brkt1, "Expected \"", "\" for while conditions, but not found");
    NEXT_T;
    node_t *left = GetLessMoreEq(token);

    CHECK_TOKEN(lang_op_brkt2, "Expected \"", "\" for end while conditions, but not found");
    NEXT_T;

    CHECK_TOKEN(lang_op_brkt1, "Expected \"", "\" for while body, but not found");
    NEXT_T;
    node_t *right = Get_commands(token);

    CHECK_TOKEN(lang_op_brkt2, "Expected \"", "\" for end while body, but not found");
    NEXT_T;
    node_t *inner = MakeLangOp(lang_op_while, left, right);
    return inner;
}

node_t *GetInit(token_t ** const token)
{
    yaissert(token);

    if(!((*token) != NULL && TOKEN_TYPE == var))
    {
        SyntaxError("Expected var name but not found", (*token));
        return NULL;
    }
    node_t *left = (*token)->node_p;
    NEXT_T;

    CHECK_TOKEN(lang_op_assign, "Expected \"", "\" for assignment var but not found");
    NEXT_T;
    node_t *right = Get_add_sub(token);
    node_t *node_p = MakeLangOp(lang_op_init, left, right);
    return node_p;
}

node_t *GetLessMoreEq(token_t ** const token)
{
    yaissert(token);

    node_t *left = Get_add_sub(token);
    if(left == NULL) return NULL;

    while(*token != NULL 
          && (TOKEN_TYPE == lang_op)
          && (LANG_VAL == lang_op_equal
          ||  LANG_VAL == lang_op_less_eq || LANG_VAL == lang_op_more_eq 
          ||  LANG_VAL == lang_op_less    || LANG_VAL == lang_op_more))
    {
        lang_operations op = LANG_VAL;
        NEXT_T;

        node_t *right = Get_add_sub(token);
        left = MakeLangOp(op, left, right);
    }
    return left;
}

node_t *Get_add_sub(token_t ** const token)
{
    yaissert(token);

    node_t *left = Get_mul_div(token);
    if(left == NULL) return NULL;

    while(*token != NULL
          && TOKEN_TYPE == lang_op
          && (LANG_VAL == lang_op_add || LANG_VAL == lang_op_sub))
    {
        lang_operations op = LANG_VAL;
        NEXT_T;

        node_t *right = Get_mul_div(token);
        left = MakeLangOp(op, left, right);
    }
    return left;
}

node_t *Get_mul_div(token_t ** const token)
{
    yaissert(token);

    node_t *left = Get_brkt(token);

    while(*token != NULL
          && TOKEN_TYPE == lang_op
          && (LANG_VAL == lang_op_mul || LANG_VAL == lang_op_div))
    {
        lang_operations op = LANG_VAL;
        NEXT_T;

        node_t *right = Get_brkt(token);
        left = MakeLangOp(op, left, right);
    }
    return left;
}

node_t *Get_brkt(token_t ** const token)
{
    yaissert(token);

    if(*token == NULL)
    {
        SyntaxError("Unexpected end of expression");
        return NULL;
    }

    if(TOKEN_TYPE == lang_op && LANG_VAL == lang_op_brkt1)
    {
        NEXT_T;

        node_t *inner = Get_add_sub(token);
        CHECK_TOKEN(lang_op_brkt2, "Expected \"", "\" but not found");

        NEXT_T;
        return inner;
    }

    if(TOKEN_TYPE == num) return Get_number(token);
    if(TOKEN_TYPE == var) return Get_var(token);

    Mk_dump_lang_error(lang_op_brkt1, (*token), "Expected number, variable or \"", "\" but not found");
    return NULL;
}

node_t *Get_number(token_t ** const token)
{
    yaissert(token);

    if(*token == NULL || TOKEN_TYPE != num)
    {
        SyntaxError("Expected number", (*token));
        return NULL;
    }

    node_t *node_p = (*token)->node_p;
    NEXT_T;
    return node_p;
}

node_t *Get_var(token_t ** const token)
{
    yaissert(token);

    if(*token == NULL || TOKEN_TYPE != var)
    {
        SyntaxError("Expected variable", (*token));
        return NULL;
    }

    node_t *node_p = (*token)->node_p;
    NEXT_T;
    return node_p;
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

void Mk_dump_lang_error(lang_operations op, token_t * const token, const char *text1, const char *text2)
{
    char *error_text = MkErrorWithOp(GetLangOpName(op), text1, text2);
    SyntaxError(error_text, token);
    free(error_text);
}

#undef Mk_dump_lang_error
#undef Mk_dump_lang_error
#undef NEXT_T
#undef TOKEN_TYPE
#undef LANG_VAL
#undef LANG_VAL