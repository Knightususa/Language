#ifndef GRAPHVIZ_FUNC_H
#define GRAPHVIZ_FUNC_H

#include <math.h>
#include "./types.h"
#include "../Frontend/tokenizer.h"

void MkDotFileMathTree(const char *file_name, const node_t *tree);
void WriteGraphSettings(FILE *file);

void WriteMathTree(FILE *file, const node_t *tree);
void WriteMathNodes(FILE *file, const node_t *tree);
void WriteMathTreeChain(FILE *file, const node_t *tree);

void CompileDotFile(const char *inputFile, const char *outputFile);
void MkHTMLFileList(char *htmlFileName, char *imageFileName);
#endif
//end ifndef GRAPHVIZ_FUNC_H