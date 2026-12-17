#include "../include/syntax_errors.h"

FILE *SyntaxError(const char *str)
{
    printf(_RED "%s" _RESET, str);
    return PrintErrorToLog(str);
}

FILE *PrintErrorToLog(const char *str)
{
    static FILE *file = NULL;
    if(file == NULL)
        file = fopen(LOG_FILE_NAME, "w");
    
    fprintf(file, "%s", str);
    return file;
}
