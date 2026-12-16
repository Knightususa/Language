#ifndef TOKENIZER_H
#define TOKENIZER_H

#include "./types.h"
#include "./syntax_errors.h"

token_t *CreateToken(value_t value, int index, int line);

#endif