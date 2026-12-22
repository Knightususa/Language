#ifndef TYPES_H
#define TYPES_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "./common.h"

#define STR(x) #x

const int MAX_VAR_IN_NAMESPACE = 100;
const char OUT_AST_FILENAME[] = "./out_files/ast_raw.txt";
const int var_max_name_len = 64;
const int MAX_N_FUNC = 50;

enum value_type
{
    num,
    var,
    func,
    var_n,
    lang_op
};

#define STR(x) #x

  //        name           program_form        is_essential

#define LANG_OP_LIST(X_MACRO)\
    X_MACRO(add,                +,                  1)\
    X_MACRO(sub,                -,                  1)\
    X_MACRO(mul,                *,                  1)\
    X_MACRO(div,                /,                  1)\
    X_MACRO(brkt1,              {,                  1)\
    X_MACRO(brkt2,              },                  1)\
    X_MACRO(equal,              ==,                 1)\
    X_MACRO(less_eq,            <=,                 1)\
    X_MACRO(more_eq,            >=,                 1)\
    X_MACRO(less,               <,                  1)\
    X_MACRO(more,               >,                  1)\
    X_MACRO(input,              input,              1)\
    X_MACRO(output,             output,             1)\
    X_MACRO(if,                 if,                 1)\
    X_MACRO(else,               else,               1)\
    X_MACRO(while,              while,              1)\
    X_MACRO(assign,             =,                  1)\
    X_MACRO(init,               var,                1)\
    X_MACRO(call,               call,               1)\
    X_MACRO(return,             return,             1)\
    X_MACRO(call_var_connect,   _CALL_VAR_CONNECT_, 0)\
    X_MACRO(def_var_connect,    _DEF_VAR_CONNECT_,  0)\
    X_MACRO(func_connect,       _FUNC_CONNECT_,     0)\
    X_MACRO(connect,            _CONNECT_,          0)\
    X_MACRO(define,             define,             1)

enum lang_operations
{
    #define X_MACRO(name, program_form, is_essential) lang_op_##name,
    LANG_OP_LIST(X_MACRO) 
    lang_op_count,
    #undef X_MACRO
};

union values
{
    uint64_t raw;
    lang_operations lang_op;
    char *var;
    int var_number;
    double num;
};

struct value_t
{
    value_type type;
    values val;
};

struct node_t
{
    value_t val;
    node_t *parent;
    node_t *left;
    node_t *right;
};

struct token_t
{
    int column;
    int line;
    node_t *node_p;
    token_t *next;
};

const char *GetLangOpName(lang_operations operation);
token_t *CreateToken(value_t value, int column, int line);
void SetChildren(node_t *parent, node_t *left, node_t *right);
node_t *CreateNode(value_t value);

#endif