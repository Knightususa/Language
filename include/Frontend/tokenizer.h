#ifndef TOKENIZER_H
#define TOKENIZER_H

#include "../Common/types.h"
#include "./syntax_errors.h"
#include "math.h"

const int var_max_name_len = 64;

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

struct tokenizer_context
{
    const char *str;
    int str_p;
    int line_start;
    int line;
};

token_t *CreateToken(value_t value, int column, int line);
token_t *SplitOnTokens(const char *str);

const char *GetLangOpName(lang_operations operation);

token_t *ParserLangOp(tokenizer_context *context);
token_t *ParserNumber(tokenizer_context *context);
token_t *ParserVar(tokenizer_context *context);

bool Skip_crlf(tokenizer_context *context);
bool Skip_spaces_and_comments(tokenizer_context *context);
bool Skip_spaces(tokenizer_context *context);
bool Skip_comments(tokenizer_context *context);

void PrintTokensChain(token_t * const token);

#endif