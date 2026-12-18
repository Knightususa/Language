#include "../include/tokenizer.h"

token_t *CreateToken(value_t value, int index, int line)
{
    token_t *token = (token_t *)safe_calloc(1, sizeof(token_t));
    if(token == NULL)
        printf(_RED "Can't allocate memory for token\n" _RESET);  

    node_t *node_p = (node_t *)safe_calloc(1, sizeof(node_t)); 
    if(node_p == NULL)
        printf(_RED "Can't allocate memory for node\n" _RESET);  
    token->node_p = node_p;

    token->index = index;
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

    int index = 0;
    int line = 1;

    int p = 0;
    token_t *first_token = NULL;
    token_t *prev_token = NULL;
    while(true)
    {
        token_t *token = NULL;
        bool is_crlf = Skip_crlf(str, &p, &line);
        bool is_space_or_comments = Skip_spaces_and_comments(str, &p);
        if((token = ParserLangOp(str, &p, &index, &line)) != NULL)
        {
            CHAIN_TOKENS(first_token, prev_token, token);
            continue;
        }

        if((token = ParserMathOp(str, &p, &index, &line)) != NULL)
        {
            CHAIN_TOKENS(first_token, prev_token, token);
            continue;
        }

        if((token = ParserNumber(str, &p, &index, &line)) != NULL)
        {
            CHAIN_TOKENS(first_token, prev_token, token);
            continue;
        }

        if((token = ParserVar(str, &p, &index, &line)) != NULL)
        {
            CHAIN_TOKENS(first_token, prev_token, token);
            continue;
        }
        if(!(is_space_or_comments || is_crlf) || (str[p] == '\0'))
            break;
    }
    return first_token;
}

bool Skip_crlf(const char *str, int *p, int *line)
{
    yaissert(str);
    yaissert(p);
    yaissert(line);

    bool is_have_crlf = false;
    while(str[*p] == '\n' || str[*p] == '\r')
    {
        is_have_crlf = true;
        if(str[*p] == '\n')
            (*line)++;
        (*p)++;
    }
    return is_have_crlf;
}

bool Skip_spaces_and_comments(const char *str, int *p)
{
    yaissert(str);
    yaissert(p);

    bool is_smth_edit_now = true;
    bool is_smth_edit = false;
    while(is_smth_edit_now)
    {
        is_smth_edit_now = false;
        is_smth_edit_now = Skip_spaces(str, p) || Skip_comments(str, p);
        if(is_smth_edit_now)
            is_smth_edit = true;
    }
    return is_smth_edit;
}

bool Skip_spaces(const char *str, int *p)
{
    yaissert(str);
    yaissert(p);

    bool is_have_any_spaces = false;
    while(str[*p] == ' ')
    {
        is_have_any_spaces = true;
        (*p)++;
    }
    return is_have_any_spaces;
}

bool Skip_comments(const char *str, int *p)
{
    yaissert(str);
    yaissert(p);

    if(str[*p] == '#')
    {
        (*p)++;
        while(str[*p] != '#' && str[*p] != '\r' && str[*p] != '\n' && str[*p] != '\0')
            (*p)++;
        if(str[*p] == '#')
            (*p)++;
        return true;
    }
    return false;
}

token_t *ParserLangOp(const char *str, int *p, int *index, int *line)
{
    yaissert(str);
    yaissert(p);
    yaissert(index);
    yaissert(line);

    lang_operations operation = lang_op_count;
    #define X_MACRO(name, program_form, argc)\
    if(strncmp(str + *p, #program_form, strlen(#program_form)) == 0)\
    {\
        operation = lang_op_##name;\
        (*p) += strlen(#program_form);\
    }

    //TODO циклы strnlen, которые можно вычислить на этапе компиляции O(0)
    LANG_OP_LIST(X_MACRO)
    #undef X_MACRO

    if(operation == lang_op_count)
        return NULL;
    
    value_t value;
    value.type = lang_op;
    value.val.lang_op = operation;
    token_t *token = CreateToken(value, *index, *line);
    (*index)++;
    return token;
}

token_t *ParserMathOp(const char *str, int *p, int *index, int *line)
{
    yaissert(str);
    yaissert(p);
    yaissert(index);
    yaissert(line);

    math_operations operation = math_op_count;
    #define X_MACRO(name, program_form, argc)\
    if(strncmp(str + *p, #program_form, strlen(#program_form)) == 0)\
    {\
        operation = math_op_##name;\
        (*p) += strlen(#program_form);\
    }

    MATH_OP_LIST(X_MACRO)
    #undef X_MACRO

    if(operation == math_op_count)
        return NULL;

    value_t value;
    value.type = math_op;
    value.val.math_op = operation;
    token_t *token = CreateToken(value, *index, *line);
    (*index)++;
    return token;
}

token_t *ParserNumber(const char *str, int *p, int *index, int *line)
{
    yaissert(str);
    yaissert(p);
    yaissert(index);
    yaissert(line);
    
    //TODO strtod

    if('0' <= str[*p] && str[*p] <= '9')
    {
        double res = 0;
        while('0' <= str[*p] && str[*p] <= '9')
            res = res * 10 + str[(*p)++] - '0';

        double frac = 0;
        int n_dig = 0;
        if(str[*p] == '.')
        {
            (*p)++;
            while('0' <= str[*p] && str[*p] <= '9')
            {
                frac = frac * 10 + str[(*p)++] - '0';
                n_dig++;
            }
            frac /= pow(10, n_dig);
            res += frac;
        }
        
        value_t value;
        value.type = num;
        value.val.num = res;
        token_t *token = CreateToken(value, *index, *line);
        (*index)++;
        return token;
    }
    else
        return NULL;
}

token_t *ParserVar(const char *str, int *p, int *index, int *line)
{
    yaissert(str);
    yaissert(p);
    yaissert(index);
    yaissert(line);

    
    char *var_name = (char *)safe_calloc(var_max_name_len, sizeof(char));
    int p1 = 0; 
    while(str[*p] != ' ' && str[*p] != '\r' && str[*p] != '\n' && str[*p] != '\0')
        var_name[p1++] = str[(*p)++];

    if(strlen(var_name) == 0)
    {
        free(var_name);
        return NULL;
    }

    value_t value;
    value.type = var;
    value.val.var = var_name;
    token_t *token = CreateToken(value, *index, *line);
    (*index)++;
    return token;
}
// вайбкод->
const char *GetMathOpName(math_operations operation)
{
    switch(operation)
    {
        #define X_MACRO(name, program_form, argc) case math_op_##name: return #program_form;
        MATH_OP_LIST(X_MACRO)
        #undef X_MACRO
        case math_op_count:
        default:
            printf(_RED "Invalid math op %i\n" _RESET, operation);
            return NULL;
    }
}

//TODO капипаст
const char *GetLangOpName(lang_operations operation)
{
    switch(operation)
    {
        #define X_MACRO(name, program_form, argc) case lang_op_##name: return #program_form;
        LANG_OP_LIST(X_MACRO)
        #undef X_MACRO
        case lang_op_count:
        default:
            printf(_RED "Invalid lang op %i\n" _RESET, operation);
            return NULL;
    }
}

void PrintTokensChain(token_t *token) //TODO const
{
    if(token == NULL)
        return;
    
    printf("|- line: %-3i index: %-4i ", token->line, token->index);
    switch(token->node_p->val.type)
    {
        case lang_op:
            printf("%-8s = \"%s\"\n", "lang_op", GetLangOpName(token->node_p->val.val.lang_op));
            break;

        case math_op:
            printf("%-8s = \"%s\"\n", "math_op", GetMathOpName(token->node_p->val.val.math_op));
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
        printf("|\n");
    PrintTokensChain(token->next);
}