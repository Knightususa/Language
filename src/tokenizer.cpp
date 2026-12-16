#include "../include/tokenizer.h"

int GetG0(const char *str)
{
    int p = 0;
    int val = GetN();
    if(str[p] != '$')
        SyntaxError("Expected $\n");
    p++;
    return val;
}

int GetN(const char *str, int *p)
{
    int val = 0;
    while('0' <= str[*p] && str[*p] <= '9')
    {
        val = val * 10 + str[*p] - '0';
        (*p)++;
    }
}

int GetE()
{
    int val = GetN();
    while(s[p] == '+' || s[p] == '-')
    {
        int op = s[p];
        p++;
        int val2 = GetN();
        if(op == '+')
            val += val2;
        else
            val -= val2;
    }
    return val;
}

int GetP()
{
    if(s[p] == '(')
    {
        p++;
        int val = GetE();
        assert(s[p] == ')');
        p++;
        return val;
    }
    else
        return GetN();
}

token_t *CreateToken(value_t value, int index, int line)
{
    token_t *token = (token_t *)safe_calloc(1, sizeof(token_t));
    if(token == NULL)
        printf(_RED "Can't allocate memory for token\n" _RESET);  

    token->index = index;
    token->line = line;
    token->next = NULL;

    token->node_p->parent = NULL;
    token->node_p->left = NULL;
    token->node_p->right = NULL;

    token->node_p->val = value;
    return token;
}

token_t *SplitOnTokens(const char *str)
{
    int index = 0;
    int line = 0;

    int p = 0;
    while(true)
    {
        ParserNumber(str, &p, &index, &line);
        ParserVar(str, &p, &index, &line);
    }
}

token_t *ParserNumber(const char *str, int *p, int *index, int *line)
{
    if('0' <= str[*p] && str[*p] <= '9')
    {
        double res = 0;
        while('0' <= str[*p] && str[*p] <= '9')
            res = res * 10 + str[(*p)++];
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
    if('0' <= str[*p] && str[*p] <= '9')
    {
        double res = 0;
        while('0' <= str[*p] && str[*p] <= '9')
            res = res * 10 + str[(*p)++];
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