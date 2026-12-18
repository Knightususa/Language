#ifndef TOKENIZER_H
#define TOKENIZER_H

#include "./types.h"
#include "./syntax_errors.h"
#include "math.h"

const int var_max_name_len = 64;

token_t *CreateToken(value_t value, int index, int line);

#define CHAIN_TOKENS(first_token, prev_token, token)\
{\
    if(prev_token != NULL)\
    {\
        prev_token->next = token;\
        prev_token = token;\
    }\
    else\
    {\
        if(first_token == NULL)\
            first_token = token;\
        prev_token = token;\
    }\
}

token_t *SplitOnTokens(const char *str);

const char *GetMathOpName(math_operations operation);
const char *GetLangOpName(lang_operations operation);

token_t *ParserLangOp(const char *str, int *p, int *index, int *line);
token_t *ParserMathOp(const char *str, int *p, int *index, int *line);
token_t *ParserNumber(const char *str, int *p, int *index, int *line);
token_t *ParserVar(const char *str, int *p, int *index, int *line);

bool Skip_crlf(const char *str, int *p, int *line);
bool Skip_spaces_and_comments(const char *str, int *p);
bool Skip_spaces(const char *str, int *p);
bool Skip_comments(const char *str, int *p);

void PrintTokensChain(token_t *token);

#endif