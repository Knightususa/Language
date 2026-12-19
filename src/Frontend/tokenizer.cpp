#include "../../include/Frontend/tokenizer.h"

#define STR_T context->str
#define STR_P_T context->str_p
#define LINE_START_T context->line_start
#define LINE_T context->line

token_t *CreateToken(value_t value, int column, int line)
{
    token_t *token = (token_t *)safe_calloc(1, sizeof(token_t));
    if(token == NULL)
        printf(_RED "Can't allocate memory for token\n" _RESET);  

    node_t *node_p = (node_t *)safe_calloc(1, sizeof(node_t)); 
    if(node_p == NULL)
        printf(_RED "Can't allocate memory for node\n" _RESET);  
    token->node_p = node_p;

    token->column = column;
    token->line = line;
    token->next = NULL;
    
    token->node_p->val.type = value.type;
    token->node_p->val.val.raw = value.val.raw;
    token->node_p->parent = NULL;
    token->node_p->left = NULL;
    token->node_p->right = NULL;

    return token;
}

token_t *SplitOnTokens(const char *str)
{
    yaissert(str);

    tokenizer_context context = {.str = str, .str_p = 0, .line_start = 0, .line = 1};
    token_t *first_token = NULL;
    token_t *prev_token = NULL;


    while(true)
    {
        token_t *token = NULL;
        bool is_crlf = Skip_crlf(&context);
        bool is_space_or_comments = Skip_spaces_and_comments(&context);
        if((token = ParserLangOp(&context)) != NULL)
        {
            CHAIN_TOKENS(first_token, prev_token, token);
            continue;
        }

        if((token = ParserNumber(&context)) != NULL)
        {
            CHAIN_TOKENS(first_token, prev_token, token);
            continue;
        }

        if((token = ParserVar(&context)) != NULL)
        {
            CHAIN_TOKENS(first_token, prev_token, token);
            continue;
        }
        if(!(is_space_or_comments || is_crlf) || (context.str[context.str_p] == '\0'))
            break;
    }
    return first_token;
}

bool Skip_crlf(tokenizer_context *context)
{
    yaissert(context);
    yaissert(STR_T);

    bool is_have_crlf = false;
    int line_old = LINE_T;
    while(STR_T[STR_P_T] == '\n' || STR_T[STR_P_T] == '\r')
    {
        is_have_crlf = true;
        if(STR_T[STR_P_T] == '\n')
            LINE_T++;
        STR_P_T++;
    }
    if(line_old != LINE_T)
        LINE_START_T = STR_P_T;
    return is_have_crlf;
}

bool Skip_spaces_and_comments(tokenizer_context *context)
{
    yaissert(context);
    yaissert(STR_T);

    bool is_smth_edit_now = true;
    bool is_smth_edit = false;
    while(is_smth_edit_now)
    {
        is_smth_edit_now = false;
        is_smth_edit_now = Skip_spaces(context) || Skip_comments(context);
        if(is_smth_edit_now)
            is_smth_edit = true;
    }
    return is_smth_edit;
}

bool Skip_spaces(tokenizer_context *context)
{
    yaissert(context);
    yaissert(STR_T);

    bool is_have_any_spaces = false;
    while(STR_T[STR_P_T] == ' ')
    {
        is_have_any_spaces = true;
        STR_P_T++;
    }
    return is_have_any_spaces;
}

bool Skip_comments(tokenizer_context *context)
{
    yaissert(context);
    yaissert(STR_T);

    if(STR_T[STR_P_T] == '#')
    {
        STR_P_T++;
        while(STR_T[STR_P_T] != '#' && STR_T[STR_P_T] != '\r' && STR_T[STR_P_T] != '\n' && STR_T[STR_P_T] != '\0')
            STR_P_T++;
        if(STR_T[STR_P_T] == '#')
            STR_P_T++;
        return true;
    }
    return false;
}

token_t *ParserLangOp(tokenizer_context *context)
{
    yaissert(context);
    yaissert(STR_T);

    lang_operations operation = lang_op_count;

    int delta = STR_P_T - LINE_START_T;
    #define X_MACRO(name, program_form, is_essential)\
    {\
        int len = (int)strlen(#program_form);\
        if (strncmp(STR_T + STR_P_T, #program_form, len) == 0 && is_essential)\
        {\
            operation = lang_op_##name;\
            STR_P_T += len;\
            break;\
        }\
    }

    do
    {
        LANG_OP_LIST(X_MACRO)
    }while(0);
    #undef X_MACRO

    if(operation == lang_op_count)
        return NULL;
    
    value_t value;
    value.type = lang_op;
    value.val.lang_op = operation;
    token_t *token = CreateToken(value, delta + 1, LINE_T);
    return token;
}

token_t *ParserNumber(tokenizer_context *context)
{
    yaissert(context);
    yaissert(STR_T);
    
    //TODO strtod

    int delta = STR_P_T - LINE_START_T;
    if('0' <= STR_T[STR_P_T] && STR_T[STR_P_T] <= '9')
    {
        double res = 0;
        while('0' <= STR_T[STR_P_T] && STR_T[STR_P_T] <= '9')
            res = res * 10 + STR_T[STR_P_T++] - '0';

        double frac = 0;
        int n_dig = 0;
        if(STR_T[STR_P_T] == '.')
        {
            STR_P_T++;
            while('0' <= STR_T[STR_P_T] && STR_T[STR_P_T] <= '9')
            {
                frac = frac * 10 + STR_T[STR_P_T++] - '0';
                n_dig++;
            }
            frac /= pow(10, n_dig);
            res += frac;
        }
        
        value_t value;
        value.type = num;
        value.val.num = res;
        token_t *token = CreateToken(value, delta + 1, LINE_T);
        return token;
    }
    else
        return NULL;
}

token_t *ParserVar(tokenizer_context *context)
{
    yaissert(context);
    yaissert(STR_T);

    char *var_name = (char *)safe_calloc(var_max_name_len, sizeof(char));
    int p1 = 0; 
    int delta = STR_P_T - LINE_START_T;
    while(STR_T[STR_P_T] != ' ' && STR_T[STR_P_T] != '\r' && STR_T[STR_P_T] != '\n' && STR_T[STR_P_T] != '\0')
        var_name[p1++] = STR_T[STR_P_T++];

    if(strlen(var_name) == 0)
    {
        free(var_name);
        return NULL;
    }

    value_t value;
    value.type = var;
    value.val.var = var_name;
    token_t *token = CreateToken(value, delta + 1, LINE_T);
    return token;
}
// вайбкод->
//TODO капипаст
const char *GetLangOpName(lang_operations operation)
{
    switch(operation)
    {
        #define X_MACRO(name, program_form, is_essential) case lang_op_##name: return #program_form;
        LANG_OP_LIST(X_MACRO)
        #undef X_MACRO
        case lang_op_count:
        default:
            printf(_RED "Invalid lang op %i\n" _RESET, operation);
            return NULL;
    }
}

void PrintTokensChain(token_t * const token) //TODO const
{
    if(token == NULL)
        return;
    
    printf("|- line: %-3i column: %-4i ", token->line, token->column);
    switch(token->node_p->val.type)
    {
        case lang_op:
            printf("%-8s = \"%s\"\n", "lang_op", GetLangOpName(token->node_p->val.val.lang_op));
            break;

        case var:
            printf("%-8s = \"%s\"\n", "var", token->node_p->val.val.var);   
            break;

        case num:
            printf("%-8s = \"%lg\"\n", "num", token->node_p->val.val.num);
            break;
        
        default:
            printf(_RED "Unknown type of val.type %i\n" _RESET, token->node_p->val.type);
            break;
    }

    if(token->next != NULL && token->next->line > token->line)
    {
        for(int i = 0; i < token->next->line - token->line; i++)
            printf("|\n");
    }
    PrintTokensChain(token->next);
}

#undef STR_T
#undef STR_P_T
#undef LINE_START_T
#undef LINE_T