#ifndef PARSER_H
#define PARSER_H

#include "../../include/Common/reader.h"
#include <math.h>
#include "../Common/graphviz_func.h"

struct func_t
{
    char *name;
    int size;
};

struct parser_context
{
    const char *str;
    int str_p;
};

struct Tree_t
{
    char *value;
    Tree_t *left;
    Tree_t *right;
    Tree_t *parent;
};

node_t *AST_parser(func_t **funcs_out);
func_t *GetFuncs(parser_context *context);
void Skip_to_new_line(parser_context *context);
node_t *ParserTree(parser_context *context);
node_t *ParserTextTree(Tree_t *tree);
node_t *ParserLangOp(char *text);
node_t *CreateNode(value_t value);
node_t *ParserNumber(char *text);
node_t *ParserVar(char *text);
Tree_t *ReadTreeFromFile(parser_context *context);
Tree_t *ReadNodeFromFile(parser_context *context);
Tree_t *CreateTree(char *value);


#endif