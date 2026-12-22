#ifndef MAKE_ASM_CODE_H
#define MAKE_ASM_CODE_H

#include "../Common/parser.h"

struct asm_context
{
    FILE *file;
    node_t *tree;
    //TODO const
    func_t *funcs;
    char *cur_func;
    int px;
    int if_count;
    int tabs_n;
};

enum px_action
{
    px_increase,
    px_decrease
};

void MakeAsmCode(const char *file_name, node_t *tree, func_t *funcs);
void MakeAsmCode_internal(asm_context *context);
void PrintVal(asm_context *context);

void WriteFuncConnect(asm_context *context);
void WriteDefConnect(asm_context *context);
void WriteCallConnect(asm_context *context);
void WriteConnect(asm_context *context);
void WriteCall(asm_context *context);
void WriteReturn(asm_context *context);
void WriteDefine(asm_context *context);
void WriteAssign(asm_context *context);
void WriteMathOp(asm_context *context);
void WriteMathOp_internal(asm_context *context);
void WriteIf(asm_context *context);
void WriteOutput(asm_context *context);

int GetFuncSize(char *func_name, func_t *funcs);
void UpdateBx(asm_context *context, int size_func, px_action action);
void WriteTabs(FILE *file, int tabs_n);

void CheckContext(asm_context *context);

#endif