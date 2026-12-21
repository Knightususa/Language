#include "../../include/Backend/make_asm_code.h"

void MakeAsmCode(const char *file_name, node_t *tree, func_t *funcs)
{
    yaissert(file_name);
    yaissert(funcs);
    if(tree == NULL)
        return;
    FILE *file = safe_fopen(file_name, "w");
    int px = 0;
    
}