#include "../../include/Backend/backend.h"

int main()
{
    func_t *funcs = NULL;
    node_t *root = AST_parser(&funcs);
    MkDotFileMathTree("./out_files/ast_backend.dot", root);
    CompileDotFile("./out_files/ast_backend.dot",
                   "./out_files/ast_backend.svg");

    MakeAsmCode("./Code_txt/processor.txt", root, funcs);
}