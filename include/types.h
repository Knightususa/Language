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
    math_op,
    lang_op
};

  //        name    program_form   argc

#define MATH_OP_LIST(X_MACRO)\
    X_MACRO(add,        +,          2)\
    X_MACRO(sub,        -,          2)\
    X_MACRO(mul,        *,          2)\
    X_MACRO(div,        /,          2)\
    X_MACRO(brkt1,      {,          0)\
    X_MACRO(brkt2,      },          0)\
    X_MACRO(equal,      ==,         2)\
    X_MACRO(less_eq,    <=,         2)\
    X_MACRO(more_eq,    >=,         2)\
    X_MACRO(less,       <,          2)\
    X_MACRO(more,       >,          2)

#define STR(x) #x
  //        name    program_form   argc
#define LANG_OP_LIST(X_MACRO)\
    X_MACRO(if,         if,         2)\
    X_MACRO(else,       else,       1)\
    X_MACRO(while,      while,      2)\
    X_MACRO(assign,     =,          2)\
    X_MACRO(init,       w,          2)

    
enum math_operations
{
    #define X_MACRO(name, program_form, argc) math_op_##name,
    MATH_OP_LIST(X_MACRO) 
    math_op_count,
    #undef X_MACRO
};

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
    math_operations math_op;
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
    int index;
    int line;
    node_t *node_p;
    token_t *next;
};

#endif