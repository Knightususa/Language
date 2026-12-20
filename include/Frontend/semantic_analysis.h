#ifndef SEMANTIC_ANALYSIS_H
#define SEMANTIC_ANALYSIS_H

#include "./tokenizer.h"
#include "./tree.h"

const int MAX_VAR_IN_NAMESPACE = 100;
const char OUT_AST_FILENAME[] = "./out_files/ast_raw.txt";

struct semantic_context
{
    token_t *token;
    char **namespaces_var;
    char **namespaces_func;
    int cur_scope;
};

node_t *MakeLangOp(lang_operations op, node_t *left, node_t *right);

node_t *GetG(token_t * const token);
node_t *Get_funcs(semantic_context *context);
node_t *Get_func(semantic_context *context);
node_t *GetCall(semantic_context *context);
node_t *GetVars(semantic_context *context);
node_t *Get_commands(semantic_context *context);
node_t *Get_command(semantic_context *context);

node_t *GetIf(semantic_context *context);
node_t *GetWhile(semantic_context *context);
node_t *GetInit(semantic_context *context);
node_t *Get_assign(semantic_context *context);

node_t *GetLessMoreEq(semantic_context *context);
node_t *Get_add_sub(semantic_context *context);
node_t *Get_mul_div(semantic_context *context);
node_t *Get_brkt   (semantic_context *context);

node_t *Get_number (semantic_context *context);
node_t *Get_var    (semantic_context *context);

char *MkErrorWithOp(const char *op_name, const char *text_before_op, const char *text_after_op);
void Mk_dump_lang_error(lang_operations op, token_t * const token, const char *text1 = NULL, const char *text2 = NULL);

bool CheckIfInNamespace(const char *var_name, char **namespaces, int *index_in_namespace = NULL);
void CleanNameSpace(char **namespaces);
int AddToNameSpace(char *var_name, char **namespaces);
void PrintNamespaces(char **namespaces);
FILE *WriteNamespaceAST(char **namespaces, char *func_name);

void WriteAST(node_t *tree, FILE *file);

#endif