#include "../../include/Common/parser.h"

#define STR_T context->str
#define STR_P_T context->str_p


node_t *AST_parser(func_t **funcs_out)
{
    const char *stringText = ReadFile(OUT_AST_FILENAME);
    yaissert(stringText);

    parser_context context = {.str = stringText, .str_p = 0};
    func_t *funcs = GetFuncs(&context);
    node_t *root = ParserTree(&context);

    if (root == NULL)
    {
        printf(_RED "AST parsing failed!\n" _RESET);
        return NULL;
    }
    *funcs_out = funcs;
    return root;
}


func_t *GetFuncs(parser_context *context)
{
    yaissert(context);

    int count_func = -1;
    func_t *funcs = (func_t *)safe_calloc(MAX_N_FUNC, sizeof(func_t));
    while (STR_T[STR_P_T] != '\0')
    {
        if ('0' <= STR_T[STR_P_T] && STR_T[STR_P_T] <= '9')
        {
            if (count_func < 0)
                break;

            funcs[count_func].size++;
            Skip_to_new_line(context);
        }
        else if (STR_T[STR_P_T] == '(')
            break;
        else
        {
            if (count_func + 1 >= MAX_N_FUNC)
                break;

            count_func++;
            char *buff = (char *)safe_calloc(var_max_name_len + 1, sizeof(char));
            sscanf(STR_T + STR_P_T, "%64[^\n\r ]", buff);
            funcs[count_func].name = strdup(buff);
            free(buff);
            Skip_to_new_line(context);
        }
    }

    return funcs;
}


void Skip_to_new_line(parser_context *context)
{
    yaissert(context);

    while (STR_T[STR_P_T] != '\0' && STR_T[STR_P_T] != '\n')
        STR_P_T++;

    if (STR_T[STR_P_T] == '\n')
        STR_P_T++;

    while (STR_T[STR_P_T] == ' ' || STR_T[STR_P_T] == '\r')
        STR_P_T++;
}


node_t *ParserTree(parser_context *context)
{
    yaissert(context);

    Tree_t *tree = ReadNodeFromFile(context);
    node_t *root = ParserTextTree(tree);
    return root;
}


node_t *ParserTextTree(Tree_t *tree)
{
    if (tree == NULL)
        return NULL;

    char *val = tree->value;

    node_t *node_p = ParserLangOp(val);

    if (node_p == NULL)
        node_p = ParserNumber(val);

    if (node_p == NULL)
        node_p = ParserVar(val);

    if (node_p == NULL)
    {
        printf(_RED "Unknown AST token: %s\n" _RESET, val);
        return NULL;
    }

    node_p->left = ParserTextTree(tree->left);
    node_p->right = ParserTextTree(tree->right);

    return node_p;
}


node_t *ParserLangOp(char *text)
{
    yaissert(text);

    lang_operations operation = lang_op_count;

    #define X_MACRO(name, program_form, is_essential) \
    { \
        if (strcmp(text, #program_form) == 0) \
        { \
            operation = lang_op_##name; \
            break; \
        } \
    }

    do
    {
        LANG_OP_LIST(X_MACRO)
    }
    while (0);

    #undef X_MACRO

    if (operation == lang_op_count)
        return NULL;

    value_t value = {};

    value.type = lang_op;
    value.val.lang_op = operation;

    return CreateNode(value);
}

node_t *ParserNumber(char *text)
{
    yaissert(text);

    char *end = NULL;
    double number = strtod(text, &end);
    if (end == text || *end != '\0')
        return NULL;

    value_t value = {};
    value.type = num;
    value.val.num = number;

    return CreateNode(value);
}


node_t *ParserVar(char *text)
{
    yaissert(text);

    size_t len = strlen(text);
    if (len < 2)
        return NULL;

    value_t value = {};
    if (text[0] == '{' && text[len - 1] == '}')
    {
        value.type = func;
        char *name = (char *)safe_calloc(len - 1, sizeof(char));
        memcpy(name, text + 1, len - 2);
        value.val.var = name;
    }

    else if (text[0] == '[' && text[len - 1] == ']')
    {
        value.type = var_n;
        char *end = NULL;
        long number = strtol(text + 1, &end, 10);
        if (end == text + 1 ||
            end != text + len - 1 ||
            number < 0 ||
            number >= MAX_VAR_IN_NAMESPACE)
        {
            return NULL;
        }

        value.val.var_number = (int)number;
    }
    else
        return NULL;

    return CreateNode(value);
}

Tree_t *ReadNodeFromFile(parser_context *context)
{
    yaissert(context);

    if (STR_T[STR_P_T] != '(')
        return NULL;
    STR_P_T++;

    while (STR_T[STR_P_T] == ' ' ||
           STR_T[STR_P_T] == '\n' ||
           STR_T[STR_P_T] == '\r')
    {
        STR_P_T++;
    }
    if (STR_T[STR_P_T] == ')')
    {
        STR_P_T++;
        return NULL;
    }

    char *text = (char *)safe_calloc(var_max_name_len + 1, sizeof(char));
    int nscan = 0;
    sscanf(STR_T + STR_P_T, "%63[^()]%n", text, &nscan);
    if (nscan <= 0)
    {
        free(text);
        return NULL;
    }

    STR_P_T += nscan;
    Tree_t *tree = CreateTree(text);
    free(text);

    if (STR_T[STR_P_T] == '(')
    {
        tree->left = ReadNodeFromFile(context);
        tree->right = ReadNodeFromFile(context);
    }
    if (STR_T[STR_P_T] != ')')
    {
        printf(_RED "Expected ')' at position %d\n" _RESET, STR_P_T);
        return NULL;
    }
    STR_P_T++;

    return tree;
}


Tree_t *CreateTree(char *value)
{
    Tree_t *tree = (Tree_t *)safe_malloc(sizeof(Tree_t));

    tree->left = NULL;
    tree->right = NULL;
    tree->value = strdup(value);

    return tree;
}