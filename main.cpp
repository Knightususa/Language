#include "./include/headers.h"

void PrintTokensChain(token_t *token);

int main(int argc, char **argv)
{
    const char *str = ReadFile("input.txt");
    token_t *token = SplitOnTokens(str);
    PrintTokensChain(token);
}

void PrintTokensChain(token_t *token)
{
    if(token == NULL)
        return;
    
    printf("|- line: %-3i index: %-4i ", token->line, token->index);
    switch(token->node_p->val.type)
    {
        case lang_op:
            printf("lang_op = %s\n", GetLangOpName(token->node_p->val.val.lang_op));
            break;

        case math_op:
            printf("math_op = %s\n", GetMathOpName(token->node_p->val.val.math_op));
            break;

        case var:
            printf("var = %s\n", token->node_p->val.val.var);   
            break;

        case num:
            printf("num = %lg\n", token->node_p->val.val.num);
            break;
        
        default:
            printf(_RED "Unknown type of val.type %i\n" _RESET, token->node_p->val.type);
            break;
    }

    if(token->next != NULL && token->next->line > token->line)
        printf("|\n");
    PrintTokensChain(token->next);
}