#ifndef SYNTAX_ERRORS_H
#define SYNTAX_ERRORS_H

#include <stdio.h>
#include "../Common/colors.h"
#include "../Common/types.h"

#define LOG_FILE_NAME "./out_files/log.txt"

FILE *SyntaxError(const char *str, const token_t *token = NULL);
FILE *PrintErrorToLog(const char *str, const token_t *token = NULL);

#endif