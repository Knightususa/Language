#ifndef SEMANTIC_ANALYSIS_H
#define SEMANTIC_ANALYSIS_H

#include "./tokenizer.h"
#include "./tree.h"

struct namespace_t
{
    const char *name;
    size_t scope;
    namespace_t *next;
};

struct semantic_context
{
    token_t *token;
    namespace_t **namespaces;
    int cur_scope;
};

node_t *MakeLangOp(lang_operations op, node_t *left, node_t *right);

node_t *GetG(token_t * const token);
node_t *Get_commands(semantic_context *context);
node_t *Get_command(semantic_context *context);

node_t *GetIf(semantic_context *context);
node_t *GetWhile(semantic_context *context);
node_t *GetInit(semantic_context *context);

node_t *GetLessMoreEq(semantic_context *context);
node_t *Get_add_sub(semantic_context *context);
node_t *Get_mul_div(semantic_context *context);
node_t *Get_brkt   (semantic_context *context);

node_t *Get_number (semantic_context *context);
node_t *Get_var    (semantic_context *context);

char *MkErrorWithOp(const char *op_name, const char *text_before_op, const char *text_after_op);
void Mk_dump_lang_error(lang_operations op, token_t * const token, const char *text1 = NULL, const char *text2 = NULL);

bool CheckIfInNamespace(const char *var_name, namespace_t **namespaces, int *var_scope);
void AddToNameSpace(const char *var_name, namespace_t ***namespaces, int cur_scope);
void PrintNamespaces(namespace_t **namespaces);

#endif