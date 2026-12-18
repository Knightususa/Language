#include "../include/syntax_errors.h"

FILE *SyntaxError(const char *str)
{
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
