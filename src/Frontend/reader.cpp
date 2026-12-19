#include "../../include/Frontend/reader.h"

const char *ReadFile(const char *file_name)
{
    yaissert(file_name);

    FILE *file = fopen(file_name, "rb");
    if(file == NULL)
        printf(_RED "Can't read file \"%s\"\n", file_name);
    yaissert(file);

    struct stat fileStat = {};
    fstat(fileno(file), &fileStat);
    size_t fileSize = fileStat.st_size;

    printf("Size of file = " _GREEN "%lli bytes\n\n\n" _RESET, fileSize);
    char *stringText = (char *)safe_calloc((size_t)fileSize + 1, sizeof(char));

    if(stringText == NULL)
        printf(_RED "Can't allocate memory for string\n");
    yaissert(stringText);
    
    fread((void *) stringText, sizeof(char), fileSize, file);

    $(stringText);

    fclose(file);
    return stringText;
}