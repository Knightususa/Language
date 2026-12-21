#include "../../include/Frontend/semantic_analysis.h"

#define TOKEN_TYPE      (context->token->node_p->val.type)
#define LANG_VAL        (context->token->node_p->val.val.lang_op)
#define NEXT_T          (context->token) = (context->token->next)
#define TOKEN           (context->token)
#define TOKEN_NEXT_TYPE (TOKEN->next->node_p->val.type)
#define NEXT_LANG_VAL   (TOKEN->next->node_p->val.val.lang_op)
#define NAMESPACES_VAR  (context->namespaces_var)
#define NAMESPACES_FUNC (context->namespaces_func)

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

    char **namespaces_var  = (char **)safe_calloc(MAX_VAR_IN_NAMESPACE, sizeof(char *));
    char **namespaces_func = (char **)safe_calloc(MAX_VAR_IN_NAMESPACE, sizeof(char *));
    semantic_context context = {.token = token_in, .namespaces_var = namespaces_var, .namespaces_func = namespaces_func, .cur_scope = 0};
    node_t *root = Get_funcs(&context);
    FILE *file = WriteNamespaceAST(NULL, NULL);
    WriteAST(root, file);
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

node_t *Get_funcs(semantic_context *context)
{
    yaissert(context);

    node_t *left = Get_func(context);
    while(TOKEN != NULL && TOKEN_TYPE == lang_op && (LANG_VAL == lang_op_define || LANG_VAL == lang_op_call))
    {
        node_t *right = NULL;
        if(LANG_VAL == lang_op_define)
            right = Get_func(context);
        else
            right = GetCall(context);
        left = MakeLangOp(lang_op_connect, left, right);
    }
    return left;
}

bool CheckForRet(node_t *tree)
{
    if(tree == NULL)
        return false;
    if(tree->val.type == lang_op && tree->val.val.lang_op == lang_op_return)
        return true;
    return (CheckForRet(tree->left) || CheckForRet(tree->right));
}

node_t *Get_func(semantic_context *context)
{
    yaissert(context);

    CHECK_TOKEN(lang_op_define, "Expected \"", "\" for define function but not found");
    NEXT_T;

    if(!(TOKEN != NULL && TOKEN_TYPE == var))
    {
        SyntaxError("Expected function name");
        return NULL;
    }

    char *func_name = TOKEN->node_p->val.val.var;
    node_t *name = TOKEN->node_p;
    if(CheckIfInNamespace(func_name, NAMESPACES_FUNC))
    {
        SyntaxError("Function with this name already exist");
        return NULL;
    }
    AddToNameSpace(func_name, NAMESPACES_FUNC);
    NEXT_T;

    CHECK_TOKEN(lang_op_brkt1, "Expected \"", "\" for function vars but not found");
    NEXT_T;

    node_t *left = NULL;
    if(TOKEN != NULL && TOKEN_TYPE == lang_op && LANG_VAL == lang_op_init)
    {
        left = GetInit(context);
        while(TOKEN != NULL && TOKEN_TYPE == lang_op && LANG_VAL == lang_op_init)
        {
            node_t *right = GetInit(context);
            left = MakeLangOp(lang_op_def_var_connect, left, right);
        }
    }   

    CHECK_TOKEN(lang_op_brkt2, "Expected \"", "\" for end function vars but not found");
    NEXT_T;

    CHECK_TOKEN(lang_op_brkt1, "Expected \"", "\" for function body but not found");
    NEXT_T;

    node_t *right = Get_commands(context);

    if(!CheckForRet(right))
        SyntaxError("Control reaches end of non-void function", TOKEN);
    CHECK_TOKEN(lang_op_brkt2, "Expected \"", "\" for end function body but not found");
    NEXT_T;
    
    WriteNamespaceAST(NAMESPACES_VAR, func_name);
    CleanNameSpace(NAMESPACES_VAR);

    node_t *func = MakeLangOp(lang_op_func_connect, left, right);
    node_t *inner = MakeLangOp(lang_op_define, name, func);
    return inner;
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
    yaissert(TOKEN);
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
                    node_t *node_p = GetInit(context);
                    return node_p;
                    }

                case lang_op_call:
                    {
                    node_t *node_p = GetCall(context);
                    return node_p;
                    }

                case lang_op_return:
                    {
                    node_t *node_p = GetRet(context);
                    return node_p;
                    }

                default:
                    return NULL;
            }

        case var:
        {
            if(TOKEN_NEXT_TYPE == lang_op && NEXT_LANG_VAL == lang_op_assign)
                return Get_assign(context);
            return Get_add_sub(context);
        }

        case num:
            return Get_add_sub(context);

        default:
            return NULL;
    }
}

node_t *GetRet(semantic_context *context)
{
    yaissert(context);
    CHECK_TOKEN(lang_op_return, "Expected \"", "\" for return but not found");
    NEXT_T;

    if(!(TOKEN != NULL && (TOKEN_TYPE == var || TOKEN_TYPE == num)))
    {
        SyntaxError("Expected var name or num");
        return NULL;
    }

    // int index_var = -1;
    // if(TOKEN_TYPE == var)
    // {
    //     if(!CheckIfInNamespace(TOKEN->node_p->val.val.var, NAMESPACES_VAR, &index_var))
    //     {
    //         SyntaxError("Var with this name not define");
    //         return NULL;
    //     }
    //     TOKEN->node_p->val.type = var_n;
    //     TOKEN->node_p->val.val.var_number = index_var;
    // }
    // node_t *val = TOKEN->node_p;
    node_t *val = Get_add_sub(context);
    // NEXT_T;
    
    node_t *ret = MakeLangOp(lang_op_return, NULL, val);
    return ret;
}

node_t *GetCall(semantic_context *context)
{
    yaissert(context);

    CHECK_TOKEN(lang_op_call, "Expected \"", "\" for call function but not found");
    NEXT_T;

    if(!(TOKEN != NULL && TOKEN_TYPE == var && TOKEN_NEXT_TYPE == lang_op && NEXT_LANG_VAL == lang_op_brkt1))
    {
        SyntaxError("Expected func name");
        return NULL;
    }

    if(!CheckIfInNamespace(TOKEN->node_p->val.val.var, NAMESPACES_FUNC))
    {
        SyntaxError("Function with this name not define");
        return NULL;
    }
    node_t *func = TOKEN->node_p;
    NEXT_T;
    
    node_t *vars = GetVars(context);
    node_t *call = MakeLangOp(lang_op_call, func, vars);
    return call;
}

node_t *GetVars(semantic_context *context)
{
    yaissert(context);

    CHECK_TOKEN(lang_op_brkt1, "Expected \"", "\" for call func vars but not found");
    NEXT_T;

    node_t *left = NULL;
    int index_var = -1;
    if(TOKEN != NULL && TOKEN_TYPE == var)
    {
        if(!(CheckIfInNamespace(TOKEN->node_p->val.val.var, NAMESPACES_VAR, &index_var)))
        {
            SyntaxError("This var doesn't initialize", TOKEN);
            return NULL;
        }
        left = TOKEN->node_p;
        left->val.val.var_number = index_var;
        left->val.type = var_n;
        NEXT_T;
    }
    while(TOKEN != NULL && TOKEN_TYPE == var)
    {
        if(!(CheckIfInNamespace(TOKEN->node_p->val.val.var, NAMESPACES_VAR, &index_var)))
        {
            SyntaxError("This var doesn't initialize", TOKEN);
            return NULL;
        }
        node_t *right = TOKEN->node_p;
        right->val.val.var_number = index_var;
        right->val.type = var_n;
        NEXT_T;
        left = MakeLangOp(lang_op_call_var_connect, left, right);
    }

    CHECK_TOKEN(lang_op_brkt2, "Expected \"", "\" for end call func vars but not found");
    NEXT_T;

    return left;
}

node_t *Get_assign(semantic_context *context)
{
    yaissert(context);

    if(!(TOKEN != NULL && TOKEN_TYPE == var))
    {
        SyntaxError("Expected var name for assignment", TOKEN);
        return NULL;
    }
    int index_var = -1;
    if(!(CheckIfInNamespace(TOKEN->node_p->val.val.var, NAMESPACES_VAR, &index_var)))
    {
        SyntaxError("This var didn't initialize", TOKEN);
        return NULL;
    }
    node_t *left = TOKEN->node_p;
    left->val.val.var_number = index_var;
    left->val.type = var_n;
    NEXT_T;

    CHECK_TOKEN(lang_op_assign, "Expected \"", "\" but not found");
    NEXT_T;

    node_t *right = NULL;
    if(TOKEN != NULL && TOKEN_TYPE == lang_op && LANG_VAL == lang_op_call)
        right = GetCall(context);
    else
        right = Get_add_sub(context);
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

    CHECK_TOKEN(lang_op_init, "Expected \"", "\" for init var");
    NEXT_T;

    if(!(TOKEN != NULL && TOKEN_TYPE == var))
    {
        SyntaxError("Expected var name but not found", TOKEN);
        return NULL;
    }

    char *var_name = TOKEN->node_p->val.val.var;
    if(CheckIfInNamespace(var_name, NAMESPACES_VAR))
    {
        SyntaxError("Var with this name already exist", TOKEN);
        return NULL;
    }
    node_t *left = TOKEN->node_p;
    NEXT_T;

    node_t *right = NULL;
    if(TOKEN != NULL && TOKEN_TYPE == lang_op && LANG_VAL == lang_op_assign)
    {
        NEXT_T;

        if(TOKEN != NULL && TOKEN_TYPE == lang_op && LANG_VAL == lang_op_call)
            right = GetCall(context);
        else
            right = Get_add_sub(context);
    }
    int index_var = AddToNameSpace(var_name, NAMESPACES_VAR);
    left->val.val.var_number = index_var;
    left->val.type = var_n;
    node_t *node_p = MakeLangOp(lang_op_init, left, right);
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
    int index_var = -1;
    if(!(CheckIfInNamespace(TOKEN->node_p->val.val.var, NAMESPACES_VAR, &index_var)))
    {
        SyntaxError("This var didn't initialize", TOKEN);
        return NULL;
    }
    TOKEN->node_p->val.val.var_number = index_var;
    TOKEN->node_p->val.type = var_n;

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

bool CheckIfInNamespace(const char *var_name, char **namespaces, int *index_in_namespace)
{
    yaissert(var_name);
    if(namespaces == NULL)
        return false;

    char **s = namespaces;
    for(int i = 0; i < MAX_VAR_IN_NAMESPACE; i++)
    {
        if(s[i] == NULL)
            return false;
        if(strcmp(s[i], var_name) == 0)
        {
            if(index_in_namespace != NULL)
                *index_in_namespace = i;
            return true;
        }
    }
    return false;
}

void CleanNameSpace(char **namespaces)
{
    yaissert(namespaces);
    char **s = namespaces;

    for(int i = 0; i < MAX_VAR_IN_NAMESPACE; i++)
    {
        free(s[i]);
        s[i] = NULL;
    }
}

int AddToNameSpace(char *var_name, char **namespaces)
{
    yaissert(var_name);
    if(namespaces == NULL)
        return -1;

    char **s = namespaces;
    int i = 0;
    while(s[i] != NULL)
        i++;

    s[i] = strdup(var_name);
    return i;
}

void PrintNamespaces(char **namespaces)
{
    printf(_YELLOW "----------NAMESPACE----------\n" _RESET);
    if(namespaces == NULL)
    {
        printf(_YELLOW "-----------------------------\n\n" _RESET);
        return;
    }

    char **s = namespaces;
    for(int i = 0; i < MAX_VAR_IN_NAMESPACE; i++)
    {
        if(s[i] == NULL)
        {
            printf(_YELLOW "-----------------------------\n\n" _RESET);
            return;
        }
        printf("|-name: %s\n", s[i]);
    }
}

FILE *WriteNamespaceAST(char **namespaces, char *func_name)
{
    static FILE *file = NULL;
    if(namespaces == NULL || func_name == NULL)
        return file;

    if(file == NULL)
        file = safe_fopen(OUT_AST_FILENAME, "w");

    fprintf(file, "%s\n", func_name);
    for(int i = 0; i < MAX_VAR_IN_NAMESPACE; i++)
    {
        if(namespaces[i] == NULL)
            break;
        fprintf(file, "%i | %s\n", i, namespaces[i]);
    }
    return file;
}

void WriteAST(node_t *tree, FILE *file)
{
    yaissert(file);
        
    fprintf(file, "(");
    if(tree != NULL)
    {
        switch(tree->val.type)
        {
            case lang_op:
                {
                lang_operations op = tree->val.val.lang_op;
                fprintf(file, "%s", GetLangOpName(op));
                WriteAST(tree->left, file);
                WriteAST(tree->right, file);
                }
                break;
            
            case var:
                fprintf(file, "{");
                fprintf(file, "%s", tree->val.val.var);
                fprintf(file, "}");
                break;
    
            case var_n:
                fprintf(file, "[%i]", tree->val.val.var_number);
                break;
    
            case num:
                fprintf(file, "%lg", tree->val.val.num);
                break;
        }
    }
    fprintf(file, ")");
}


#undef Mk_dump_lang_error
#undef Mk_dump_lang_error
#undef NEXT_T
#undef TOKEN_TYPE
#undef LANG_VAL