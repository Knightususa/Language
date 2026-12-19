#include "../../include/Frontend/semantic_analysis.h"

#define TOKEN_TYPE      (context->token->node_p->val.type)
#define LANG_VAL        (context->token->node_p->val.val.lang_op)
#define NEXT_T          (context->token) = (context->token->next)
#define TOKEN           (context->token)
#define NAMESPACES      (context->namespaces)

#define CHECK_TOKEN(op, text1, text2)\
if(!(TOKEN != NULL && TOKEN_TYPE == lang_op && LANG_VAL == op))\
{\
    Mk_dump_lang_error((op), TOKEN, (text1), (text2));\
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

    namespace_t **namespaces = (namespace_t **)safe_calloc(1, sizeof(namespace_t *));
    semantic_context context = {.token = token_in, .namespaces = namespaces, .cur_scope = 0};
    node_t *root = Get_commands(&context);

    PrintNamespaces(context.namespaces);
    if(context.token != NULL)
    {
        value_type token_type = context.token->node_p->val.type;
        const char *token_name = NULL;

        switch(token_type)
        {
            case lang_op: token_name = GetLangOpName(context.token->node_p->val.val.lang_op); break;
            case var:     token_name = context.token->node_p->val.val.var;                    break;
            case num:     token_name = "num";                                                 break;
            default:      token_name = "unknown type";                                        break;
        }
        char *error_full_text = MkErrorWithOp(token_name, "Unexpected token \"", "\" after expretion");
        SyntaxError(error_full_text, context.token);
        free(error_full_text);
    }
    return root;
}

node_t *Get_commands(semantic_context *context) //TODO где const назуй!!!!!
{
    yaissert(context);

    node_t *left = Get_command(context);
    if(left == NULL) return NULL;

    while(TOKEN != NULL)
    {
        if(TOKEN_TYPE == lang_op && LANG_VAL == lang_op_brkt2)
            break;
            
        node_t *right = Get_command(context);
        left = MakeLangOp(lang_op_connect, left, right);
    }
    return left;
}

node_t *Get_command(semantic_context *context)
{
    yaissert(context);

    // $(TOKEN->node_p->val.type);
    // $(GetLangOpName(TOKEN->node_p->val.val.lang_op));
    switch(TOKEN_TYPE)
    {
        case lang_op: //TODO свюитч
            switch(LANG_VAL)
            {
                case lang_op_if:
                    {
                    NEXT_T;
                    node_t *node_p = GetIf(context);
                    return node_p;
                    }

                case lang_op_while:
                    {
                    NEXT_T;
                    node_t *node_p = GetWhile(context);
                    return node_p;
                    }

                case lang_op_init:
                    {
                    NEXT_T;
                    node_t *node_p = GetInit(context);
                    return node_p;
                    }

                default:
                    return NULL;
            }

        case var:
        {
            if(TOKEN->next->node_p->val.type == lang_op && TOKEN->next->node_p->val.val.lang_op == lang_op_assign)
                return Get_assign(context);
            return Get_add_sub(context);
        }

        case num:
            return Get_add_sub(context);

        default:
            return NULL;
    }
}

node_t *Get_assign(semantic_context *context)
{
    yaissert(context);

    if(!(TOKEN != NULL && TOKEN_TYPE == var))
    {
        SyntaxError("Expected varname for assignment", TOKEN);
        return NULL;
    }
    node_t *left = TOKEN->node_p;
    NEXT_T;

    CHECK_TOKEN(lang_op_assign, "Expected \"", "\" but not found");
    NEXT_T;

    node_t *right = Get_add_sub(context);
    node_t *inner = MakeLangOp(lang_op_assign, left, right);
    return inner;
}

node_t *GetIf(semantic_context *context)
{
    yaissert(context);

    //TODO вотахел
    CHECK_TOKEN(lang_op_brkt1, "Expected \"", "\" for if conditions, but not found");
    NEXT_T;
    node_t *left = GetLessMoreEq(context);

    CHECK_TOKEN(lang_op_brkt2, "Expected \"", "\" for end if conditions, but not found");
    NEXT_T;

    CHECK_TOKEN(lang_op_brkt1, "Expected \"", "\" for if body, but not found");
    NEXT_T;
    node_t *right = Get_commands(context);

    CHECK_TOKEN(lang_op_brkt2, "Expected \"", "\" for end if body, but not found");
    NEXT_T;
    node_t *inner = MakeLangOp(lang_op_if, left, right);
    return inner;
}

node_t *GetWhile(semantic_context *context)
{
    yaissert(context);

    CHECK_TOKEN(lang_op_brkt1, "Expected \"", "\" for while conditions, but not found");
    NEXT_T;
    node_t *left = GetLessMoreEq(context);

    CHECK_TOKEN(lang_op_brkt2, "Expected \"", "\" for end while conditions, but not found");
    NEXT_T;

    CHECK_TOKEN(lang_op_brkt1, "Expected \"", "\" for while body, but not found");
    NEXT_T;
    node_t *right = Get_commands(context);

    CHECK_TOKEN(lang_op_brkt2, "Expected \"", "\" for end while body, but not found");
    NEXT_T;
    node_t *inner = MakeLangOp(lang_op_while, left, right);
    return inner;
}

node_t *GetInit(semantic_context *context)
{
    yaissert(context);

    if(!(TOKEN != NULL && TOKEN_TYPE == var))
    {
        SyntaxError("Expected var name but not found", TOKEN);
        return NULL;
    }

    const char *var_name = TOKEN->node_p->val.val.var;
    if(CheckIfInNamespace(var_name, NAMESPACES))
    {
        SyntaxError("Var with this name already exist", TOKEN);
        return NULL;
    }
    node_t *left = TOKEN->node_p;
    NEXT_T;

    CHECK_TOKEN(lang_op_assign, "Expected \"", "\" for assignment var but not found");
    NEXT_T;
    node_t *right = Get_add_sub(context);
    node_t *node_p = MakeLangOp(lang_op_init, left, right);

    $(var_name);
    PrintNamespaces(NAMESPACES);

    AddToNameSpace(var_name, &NAMESPACES);
    return node_p;
}

node_t *GetLessMoreEq(semantic_context *context)
{
    yaissert(context);

    node_t *left = Get_add_sub(context);
    if(left == NULL) return NULL;

    while(TOKEN != NULL 
          && (TOKEN_TYPE == lang_op)
          && (LANG_VAL == lang_op_equal
          ||  LANG_VAL == lang_op_less_eq || LANG_VAL == lang_op_more_eq 
          ||  LANG_VAL == lang_op_less    || LANG_VAL == lang_op_more))
    {
        lang_operations op = LANG_VAL;
        NEXT_T;

        node_t *right = Get_add_sub(context);
        left = MakeLangOp(op, left, right);
    }
    return left;
}

node_t *Get_add_sub(semantic_context *context)
{
    yaissert(context);

    node_t *left = Get_mul_div(context);
    if(left == NULL) return NULL;

    while(TOKEN != NULL
          && TOKEN_TYPE == lang_op
          && (LANG_VAL == lang_op_add || LANG_VAL == lang_op_sub))
    {
        lang_operations op = LANG_VAL;
        NEXT_T;

        node_t *right = Get_mul_div(context);
        left = MakeLangOp(op, left, right);
    }
    return left;
}

node_t *Get_mul_div(semantic_context *context)
{
    yaissert(context);

    node_t *left = Get_brkt(context);

    while(TOKEN != NULL
          && TOKEN_TYPE == lang_op
          && (LANG_VAL == lang_op_mul || LANG_VAL == lang_op_div))
    {
        lang_operations op = LANG_VAL;
        NEXT_T;

        node_t *right = Get_brkt(context);
        left = MakeLangOp(op, left, right);
    }
    return left;
}

node_t *Get_brkt(semantic_context *context)
{
    yaissert(context);

    if(TOKEN == NULL)
    {
        SyntaxError("Unexpected end of expression");
        return NULL;
    }

    if(TOKEN_TYPE == lang_op && LANG_VAL == lang_op_brkt1)
    {
        NEXT_T;

        node_t *inner = Get_command(context);
        CHECK_TOKEN(lang_op_brkt2, "Expected \"", "\" but not found");

        NEXT_T;
        return inner;
    }

    if(TOKEN_TYPE == num) return Get_number(context);
    if(TOKEN_TYPE == var) return Get_var(context);

    Mk_dump_lang_error(lang_op_brkt1, TOKEN, "Expected number, variable or \"", "\" but not found");
    return NULL;
}

node_t *Get_number(semantic_context *context)
{
    yaissert(context);

    if(TOKEN == NULL || TOKEN_TYPE != num)
    {
        SyntaxError("Expected number", TOKEN);
        return NULL;
    }

    node_t *node_p = TOKEN->node_p;
    NEXT_T;
    return node_p;
}

node_t *Get_var(semantic_context *context)
{
    yaissert(context);

    if(TOKEN == NULL || TOKEN_TYPE != var)
    {
        SyntaxError("Expected variable", TOKEN);
        return NULL;
    }

    node_t *node_p = TOKEN->node_p;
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

bool CheckIfInNamespace(const char *var_name, namespace_t **namespaces)
{
    yaissert(namespaces);
    
    if(namespaces == NULL)
        return false;
    namespace_t *temp = (*namespaces);
    while(true)
    {
        if(temp == NULL || temp->name == NULL)
            return false;
        if(strcmp(temp->name, var_name) == 0)
            return true;
        temp = temp->next;
    }
}

void AddToNameSpace(const char *var_name, namespace_t ***namespaces)
{
    if(namespaces == NULL)
        return;

    if(*namespaces == NULL)
    {
        *namespaces = (namespace_t **)safe_calloc(1, sizeof(namespace_t *));
        if(!*namespaces)
        {
            printf(_RED "Can't allocate memory for new var\n" _RESET);
            return;
        }
        **namespaces = NULL;
    }

    namespace_t *temp = **namespaces;
    while(temp != NULL && temp->next != NULL)
        temp = temp->next;

    namespace_t *new_var = (namespace_t *)safe_calloc(1, sizeof(namespace_t));
    if(!new_var)
    {
        printf(_RED "Can't allocate memory for new var\n" _RESET);
        return;
    }

    new_var->name = var_name;
    new_var->next = NULL;

    if(temp != NULL)
        temp->next = new_var;
    else
        **namespaces = new_var;
}

void PrintNamespaces(namespace_t **namespaces)
{
    printf(_YELLOW "----------NAMESPACE----------\n" _RESET);
    if(namespaces == NULL)
    {
        printf(_YELLOW "-----------------------------\n\n" _RESET);
        return;
    }

    namespace_t *temp = (*namespaces);
    while(true)
    {
        if(temp == NULL || temp->name == NULL)
        {
            printf(_YELLOW "-----------------------------\n\n" _RESET);
            return;
        }
        printf("|-name: %s\n", temp->name);
        temp = temp->next;
    }
}


#undef Mk_dump_lang_error
#undef Mk_dump_lang_error
#undef NEXT_T
#undef TOKEN_TYPE
#undef LANG_VAL