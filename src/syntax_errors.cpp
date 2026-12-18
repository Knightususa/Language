#include "../include/syntax_errors.h"

FILE *SyntaxError(const char *str, const token_t *token) //TODO нейминг хуйни
{
    yaissert(str);
    
    if(token != NULL)
        printf(_RED "in line %i, column %i\n", token->line, token->column);
    
    printf(_RED "%s\n" _RESET, str);
    return PrintErrorToLog(str);
}

FILE *PrintErrorToLog(const char *str)
{
    static FILE *file = NULL;
    if(file == NULL)
        file = fopen(LOG_FILE_NAME, "w");
    
    fprintf(file, "%s\n", str);
    return file;
}
