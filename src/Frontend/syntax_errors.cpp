#include "../../include/Frontend/syntax_errors.h"

FILE *SyntaxError(const char *str, const token_t *token) //TODO нейминг хуйни
{
    yaissert(str);
    
    if(token != NULL)
        printf(_RED "in line %i, column %i\n", token->line, token->column);
    
    printf(_RED "%s\n\n" _RESET, str);
    return PrintErrorToLog(str, token);
}

FILE *PrintErrorToLog(const char *str, const token_t *token)
{
    static FILE *file = NULL;
    if(file == NULL)
        file = fopen(LOG_FILE_NAME, "w");

    if(token != NULL)
        fprintf(file, "in line %i, column %i\n", token->line, token->column);
    fprintf(file, "%s\n\n", str);
    return file;
}
