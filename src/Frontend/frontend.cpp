#include "../../include/Frontend/headers.h"

int main(int argc, char **argv)
{
    const char *str = ReadFile("./in_files/test.txt");
    token_t *token = SplitOnTokens(str);
    PrintTokensChain(token);

    node_t *root = GetG(token);
    MkDotFileMathTree("./out_files/out.dot", root);
    CompileDotFile("./out_files/out.dot", "./out_files/out.svg");
}