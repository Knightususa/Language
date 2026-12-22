#ifndef SEMANTIC_ANALYSIS_H
#define SEMANTIC_ANALYSIS_H

#include "./tokenizer.h"
#include "./sem_analysis_utility.h"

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
bool CheckForRet(node_t *tree);
node_t *Get_func(semantic_context *context);
node_t *GetRet(semantic_context *context);
node_t *GetCall(semantic_context *context);
node_t *GetVars(semantic_context *context);
node_t *Get_commands(semantic_context *context);
node_t *Get_command(semantic_context *context);

node_t *GetOutput(semantic_context *context);
node_t *GetIf(semantic_context *context);
node_t *GetWhile(semantic_context *context);
node_t *GetInit(semantic_context *context);
node_t *Get_assign(semantic_context *context);

node_t *GetLessMoreEq(semantic_context *context);
node_t *Get_add_sub(semantic_context *context);
node_t *Get_mul_div(semantic_context *context);
node_t *Get_brkt   (semantic_context *context);

node_t *GetInput(semantic_context *context);
node_t *Get_number (semantic_context *context);
node_t *Get_var    (semantic_context *context);

#endif