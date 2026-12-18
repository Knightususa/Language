#ifndef TYPES_H
#define TYPES_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "./common.h"

#define STR(x) #x

enum value_type
{
    num,
    var,
    lang_op
};

#define STR(x) #x

  //        name    program_form   argc

#define LANG_OP_LIST(X_MACRO)\
    X_MACRO(add,        +,      )\
    X_MACRO(sub,        -,      )\
    X_MACRO(mul,        *,      )\
    X_MACRO(div,        /,      )\
    X_MACRO(brkt1,      {,      )\
    X_MACRO(brkt2,      },      )\
    X_MACRO(equal,      ==,     )\
    X_MACRO(less_eq,    <=,     )\
    X_MACRO(more_eq,    >=,     )\
    X_MACRO(less,       <,      )\
    X_MACRO(more,       >,      )\
    X_MACRO(if,         if,     )\
    X_MACRO(else,       else,   )\
    X_MACRO(while,      while,  )\
    X_MACRO(assign,     =,      )\
    X_MACRO(init,       w,      )

enum lang_operations
{
    #define X_MACRO(name, program_form, argc) lang_op_##name,
    LANG_OP_LIST(X_MACRO) 
    lang_op_count,
    #undef X_MACRO
};

union values
{
    uint64_t raw;
    lang_operations lang_op;
    const char *var;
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

#endif