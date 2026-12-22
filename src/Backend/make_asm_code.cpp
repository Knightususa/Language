#include "../../include/Backend/make_asm_code.h"

#define TYPE_N      val.type
#define LANG_VAL    val.val.lang_op
#define NUM_VAL     val.val.num
#define VAR_VAL     val.val.var
#define VAR_N_VAL   val.val.var_number

#define FILE_N      context->file
#define TREE_N      context->tree
#define FUNCS_N     context->funcs
#define CUR_FUNC    context->cur_func
#define IF_N        context->if_count
#define TABS_N      context->tabs_n

#define W_SPACE WriteTabs(FILE_N, TABS_N)


void MakeAsmCode(const char *file_name, node_t *tree, func_t *funcs)
{
    yaissert(file_name);
    yaissert(funcs);
    if(tree == NULL)
        return;
    FILE *file = safe_fopen(file_name, "w");
    asm_context context = {.file = file, .tree = tree, .funcs = funcs, .cur_func = NULL, .if_count = 0, .tabs_n = 0};
    
    fprintf(file, "push 0\n");
    fprintf(file, "pop bx\n");
    fprintf(file, "сall :main\n");
    fprintf(file, "hlt\n\n\n");
    MakeAsmCode_internal(&context);
    fclose(file);
}

void MakeAsmCode_internal(asm_context *context)
{
    CheckContext(context);
    if(TREE_N == NULL)
        return;
    // PrintVal(context);

    if(TREE_N->TYPE_N == lang_op)
    {
        switch(TREE_N->LANG_VAL)
        {   
            case lang_op_add:
            case lang_op_sub:
            case lang_op_mul:
            case lang_op_div:               WriteMathOp(context);       break;
            
            case lang_op_output:            WriteOutput(context);       break;
            case lang_op_if:                WriteIf(context);           break;

            case lang_op_assign:
            case lang_op_init:              WriteAssign(context);       break;

            case lang_op_call:              WriteCall(context);         break;
            case lang_op_return:            WriteReturn(context);       break;
            
            case lang_op_call_var_connect:  WriteCallConnect(context);  break;
            case lang_op_def_var_connect:   WriteDefConnect(context);   break;
            case lang_op_func_connect:      WriteFuncConnect(context);  break;
            case lang_op_connect:           WriteConnect(context);      break;
            case lang_op_define:            WriteDefine(context);       break;
        }
    }
}

void PrintVal(asm_context *context)
{
    switch(TREE_N->TYPE_N)
    {
        case num:       printf("%lg\n", TREE_N->NUM_VAL);                   break;
        case func:      printf("%s\n", TREE_N->VAR_VAL);                    break;
        case var:       printf("%s\n", TREE_N->VAR_VAL);                    break;
        case var_n:     printf("%i\n", TREE_N->VAR_N_VAL);                  break;
        case lang_op:   printf("%s\n", GetLangOpName(TREE_N->LANG_VAL));    break;
        default: break;
    }
}

void WriteFuncConnect(asm_context *context)
{
    CheckContext(context);

    node_t *left  = TREE_N->left;
    node_t *right = TREE_N->right;

    TREE_N = TREE_N->left;
    MakeAsmCode_internal(context);

    TREE_N = right;
    MakeAsmCode_internal(context);
}

void WriteDefConnect(asm_context *context)
{
    CheckContext(context);

    node_t *left  = TREE_N->left;
    node_t *right = TREE_N->right;

    TREE_N = right;
    W_SPACE;
    fprintf(FILE_N, "pop [bx + %i] // read args\n", TREE_N->left->VAR_N_VAL);

    TREE_N = left;
    if(TREE_N->TYPE_N == lang_op && TREE_N->LANG_VAL == lang_op_def_var_connect)
        MakeAsmCode_internal(context);
    else
    {
        W_SPACE;
        fprintf(FILE_N, "pop [bx + %i] // read args\n", TREE_N->left->VAR_N_VAL);
    }
}

void WriteCallConnect(asm_context *context)
{
    CheckContext(context);

    if(TREE_N == NULL)
        return;

    if(TREE_N->TYPE_N == lang_op)
    {
        node_t *left  = TREE_N->left;
        node_t *right = TREE_N->right;
    
        TREE_N = left;
        if(TREE_N->TYPE_N == lang_op)
            WriteCallConnect(context);
        else
        {
            W_SPACE;
            fprintf(FILE_N, "push [bx + %i] // push args\n", TREE_N->VAR_N_VAL);
        }

        TREE_N = right;
        W_SPACE;
        fprintf(FILE_N, "push [bx + %i] // push args\n", TREE_N->VAR_N_VAL);
    }
    else
    {
        W_SPACE;
        fprintf(FILE_N, "push [bx + %i] // push args\n", TREE_N->VAR_N_VAL);
    }
}

void WriteConnect(asm_context *context)
{
    CheckContext(context);

    node_t *left  = TREE_N->left;
    node_t *right = TREE_N->right;

    TREE_N = left;
    MakeAsmCode_internal(context);

    TREE_N = right;
    MakeAsmCode_internal(context);
}


void WriteCall(asm_context *context)
{
    CheckContext(context);
    if(TREE_N == NULL)
        return;

    int size_func = GetFuncSize(CUR_FUNC, FUNCS_N);

    node_t *cur = TREE_N;
    TREE_N = TREE_N->right;
    WriteCallConnect(context);
    TREE_N = cur;
    
    UpdateBx(context, size_func, px_increase);

    W_SPACE;
    fprintf(FILE_N, "call :%s\n", TREE_N->left->VAR_VAL);

    UpdateBx(context, size_func, px_decrease);
}

void WriteReturn(asm_context *context)
{
    CheckContext(context);
    if(TREE_N == NULL)
        return;

    W_SPACE;
    if(TREE_N->right->TYPE_N == var_n)
        fprintf(FILE_N, "push [bx + %i]\n", TREE_N->right->VAR_N_VAL);
    else
        fprintf(FILE_N, "push %lg\n", TREE_N->right->NUM_VAL);
    W_SPACE;
    fprintf(FILE_N, "ret\n");
}


void WriteDefine(asm_context *context)
{
    CheckContext(context);
    if(TREE_N == NULL)
        return;

    W_SPACE;
    char *cur_func = CUR_FUNC;
    CUR_FUNC = TREE_N->left->VAR_VAL;
    fprintf(FILE_N, ":%s\n", CUR_FUNC);
    TABS_N++;

    TREE_N = TREE_N->right;
    MakeAsmCode_internal(context);

    CUR_FUNC = cur_func;
    TABS_N--;
}


void WriteTabs(FILE *file, int tabs_n)
{
    yaissert(file);

    for(int i = 0; i < tabs_n * 4; i++)
        fprintf(file, " ");
}

void UpdateBx(asm_context *context, int size_func, px_action action)
{
    CheckContext(context);
    if(size_func == 0)
        return;

    fprintf(FILE_N, "\n");
    W_SPACE;
    fprintf(FILE_N, "push bx //update px\n", size_func);

    W_SPACE;
    fprintf(FILE_N, "push %i //update px\n", size_func);

    W_SPACE;
    switch(action)
    {
        case px_increase:
            fprintf(FILE_N, "add //update px\n", size_func);
            break;

        case px_decrease:
            fprintf(FILE_N, "sub //update px\n", size_func);
            break;
    }

    W_SPACE;
    fprintf(FILE_N, "pop bx //update px\n");
    fprintf(FILE_N, "\n");
}

void WriteAssign(asm_context *context)
{
    CheckContext(context);
    if(TREE_N == NULL)
        return;

    if(TREE_N->right != NULL)
    {
        if(TREE_N->right->TYPE_N == num)
        {
            W_SPACE;
            fprintf(FILE_N, "push %lg\n", TREE_N->right->NUM_VAL);
        }
        else if(TREE_N->right->TYPE_N == var_n)
        {
            W_SPACE;
            fprintf(FILE_N, "push [bx + %i]\n", TREE_N->right->VAR_N_VAL);
        }
        else if(TREE_N->right->TYPE_N == lang_op && TREE_N->right->LANG_VAL == lang_op_call)
        {
            node_t *tree_now = TREE_N;
            TREE_N = TREE_N->right;
            WriteCall(context);
            TREE_N = tree_now;
        }
        else if(TREE_N->right->TYPE_N == lang_op && TREE_N->right->LANG_VAL == lang_op_input)
        {
            W_SPACE;
            fprintf(FILE_N, "in\n");
        }
        else
        {
            node_t *tree_now = TREE_N;
            TREE_N = TREE_N->right;
            WriteMathOp(context);
            TREE_N = tree_now;
        }
    }
    if(TREE_N->left != NULL)
    {
        W_SPACE;
        fprintf(FILE_N, "pop [bx + %i] //get value(assign)\n", TREE_N->left->VAR_N_VAL);
    }
}


void WriteMathOp(asm_context *context)
{
    CheckContext(context);
    if(TREE_N == NULL)
        return;

    if(TREE_N->TYPE_N != lang_op)
        return;

    node_t *tree_now = TREE_N;
    node_t *left = TREE_N->left;
    node_t *right = TREE_N->right;

    TREE_N = left;
    WriteMathOp_internal(context);
    
    TREE_N = right;
    WriteMathOp_internal(context);

    TREE_N = tree_now;

    W_SPACE;
    switch(TREE_N->LANG_VAL)
    {
        case lang_op_add:   fprintf(FILE_N, "add\n");  break;
        case lang_op_sub:   fprintf(FILE_N, "sub\n");  break;
        case lang_op_mul:   fprintf(FILE_N, "mul\n");  break;
        case lang_op_div:   fprintf(FILE_N, "div\n");  break;
    }
}

void WriteMathOp_internal(asm_context *context)
{
    CheckContext(context);
    if(TREE_N != NULL)
    {
        if(TREE_N->val.type == num)
        {
            W_SPACE;
            fprintf(FILE_N, "push %lg\n", TREE_N->NUM_VAL);
        }
        else if(TREE_N->val.type == var_n)
        {
            W_SPACE;
            fprintf(FILE_N, "push [bx + %i]\n", TREE_N->VAR_N_VAL);
        }
        else
            WriteMathOp(context);
    }
}

void WriteOutput(asm_context *context)
{
    CheckContext(context);

    if(TREE_N == NULL || TREE_N->right == NULL)
        return;
    
    if(TREE_N->right->TYPE_N == var_n)
    {
        W_SPACE;
        fprintf(FILE_N, "push [bx + %i]\n", TREE_N->right->VAR_N_VAL);
        W_SPACE;
        fprintf(FILE_N, "out\n");
    }
}

void WriteIf(asm_context *context)
{
    CheckContext(context);

    node_t *cur   = TREE_N; 
    node_t *left  = TREE_N->left;
    node_t *right = TREE_N->right;
    TREE_N = left;
    WriteMathOp(context);
    TREE_N = cur;

    if(TREE_N->left != NULL && TREE_N->left->val.type == lang_op)
    {
        switch(TREE_N->left->LANG_VAL)
        {
            case lang_op_equal:     fprintf(FILE_N, "je");      break;
            case lang_op_more:      fprintf(FILE_N, "ja");      break;
            case lang_op_more_eq:   fprintf(FILE_N, "jae");     break;
            case lang_op_less:      fprintf(FILE_N, "jb");      break;
            case lang_op_less_eq:   fprintf(FILE_N, "jbe");     break;
        }
        fprintf(FILE_N, " :if_%i\n", IF_N);
        W_SPACE;
        fprintf(FILE_N, "jmp :else_%i\n", IF_N);
        W_SPACE;
        fprintf(FILE_N, ":if_%i\n", IF_N);
        int if_count_now = IF_N;
        (IF_N)++;
        TABS_N++;

        TREE_N = TREE_N->right;
        MakeAsmCode_internal(context);
        TABS_N--;
        
        W_SPACE;
        fprintf(FILE_N, ":else_%i\n\n", if_count_now);
    }
}

int GetFuncSize(char *func_name, func_t *funcs)
{
    if(func_name == NULL)
        return 0;
    yaissert(funcs);

    for(int i = 0; i < MAX_N_FUNC; i++)
    {
        if(funcs[i].name == NULL)
            return 0;

        if(strcmp(funcs[i].name, func_name) == 0)
            return funcs[i].size;
    }
    return 0;
}

void CheckContext(asm_context *context)
{
    yaissert(context);
    yaissert(FILE_N);
    yaissert(FUNCS_N);    
}

#undef FILE_N  
#undef TREE_N  
#undef FUNCS_N 
#undef IF_N    
#undef TABS_N  

#undef TYPE_N    
#undef LANG_VAL  
#undef NUM_VAL   
#undef VAR_VAL   
#undef VAR_N_VAL 