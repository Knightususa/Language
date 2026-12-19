#include "../../include/Frontend/common.h"

#define $(...) (std::cout << #__VA_ARGS__ << " = " << (__VA_ARGS__) << std::endl, (__VA_ARGS__)) 

void *safe_calloc(size_t count, size_t size)
{
    void *pointer = calloc(count, size);
    yaiwarning(pointer != NULL, "Pointer than return calloc is NULL");
    yaissert(pointer != NULL);
    return pointer;
}

void *safe_malloc(size_t size)
{
    void *pointer = malloc(size);
    yaissert(pointer != NULL);
    memset(pointer, 0, size);
    for (size_t i = 0; i < size; i++)
    {
        yaiwarning (*(char *)((size_t)pointer + i) == 0, "Pointer than return malloc is NULL");
        yaissert(*(char *)((size_t)pointer + i) == 0);
    }
    return pointer;
}

void safe_free(void *pointer, size_t size)
{
    yaiwarning (pointer != NULL, "Pointer to data to free is NULL");
    yaissert(pointer != NULL);
    
    if(pointer != NULL)
        memset(pointer, 0, size);
    free(pointer);
    pointer = NULL;
}

FILE *safe_fopen(const char *fileName, const char *mode)
{
    yaiwarning (fileName != NULL, "Pointer to fileName is NULL");
    yaissert(fileName != NULL);

    yaiwarning (mode != NULL, "Pointer to mode is NULL");
    yaissert(mode != NULL);
    FILE *pfile = fopen(fileName, mode);

    yaiwarning (pfile != NULL, "Pointer to file is NULL");
    if(pfile == NULL)
        printf("file_name = %s\n", fileName);
    yaissert(pfile != NULL);

    return pfile;
}


size_t safe_fread(void *stringText, size_t elemSize, size_t fileSize, FILE *pFile)
{
    yaiwarning (stringText != NULL, "Pointer to stringText is NULL");
    yaissert(stringText != NULL);

    yaiwarning (elemSize != 0, "elemSize equal 0");
    yaissert(elemSize != 0);

    yaiwarning (fileSize != 0, "fileSize equal 0");
    yaissert(fileSize != 0);

    yaiwarning (pFile != NULL, "Pointer to file is NULL");
    yaissert(pFile != NULL);

    size_t nReadBytes = fread(stringText, elemSize, fileSize, pFile);

    return nReadBytes;
}