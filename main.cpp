#include "./include/headers.h"

int main(int argc, char **argv)
{
    const char *str = ReadFile("input.txt");
    token_t *token = SplitOnTokens(str);
    PrintTokensChain(token);

    node_t *root = GetG(token);
    MkDotFileMathTree("out.dot", root);
    CompileDotFile("out.dot", "out.svg");
}