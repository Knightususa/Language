#ifndef SEM_ANALYSIS_UTILITY_H
#define SEM_ANALYSIS_UTILITY_H

#include "./tokenizer.h"

char *MkErrorWithOp(const char *op_name, const char *text_before_op, const char *text_after_op);
void Mk_dump_lang_error(lang_operations op, token_t * const token, const char *text1 = NULL, const char *text2 = NULL);

bool CheckIfInNamespace(const char *var_name, char **namespaces, int *index_in_namespace = NULL);
void CleanNameSpace(char **namespaces);
int AddToNameSpace(char *var_name, char **namespaces);
void PrintNamespaces(char **namespaces);
FILE *WriteNamespaceAST(char **namespaces, char *func_name);

void WriteAST(node_t *tree, FILE *file);

#endif