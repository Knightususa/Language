#ifndef SYNTAX_ERRORS_H
#define SYNTAX_ERRORS_H

#include <stdio.h>
#include "colors.h"

#define LOG_FILE_NAME "log.txt"

FILE *SyntaxError(const char *str);
FILE *PrintErrorToLog(const char *str);

#endif