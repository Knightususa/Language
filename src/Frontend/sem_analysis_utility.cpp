#include "../../include/Frontend/sem_analysis_utility.h"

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
