#include "../include/graphviz_func.h"

void MkDotFileMathTree(char *file_name, const Tree_lang_t *tree)
{
    yaissert(file_name != NULL);
    
    char open_mode[] = "w";
    FILE *file = safe_fopen(file_name, open_mode);

    fprintf(file,   "digraph G {\n"
                    "splines = line\n");

    WriteGraphSettings(file);
    WriteMathTree(file, tree);

    fprintf(file, "}\n");

    fclose(file);
}

void WriteGraphSettings(FILE *file)
{
    fprintf(file,
        "\tgraph ["
        "bgcolor = \"#5B8298\""
        "]\n"

        "\tnode ["
        "shape = record, "
        "fontname = \"Consolas\", "
        "style = \"rounded, filled\", "
        "height = 0.5, "
        "width = 1, "
        "color = \"#86BBD8\", "
        "fontcolor = \"#E8F1F5\", "
        "penwidth = 3"
        "]\n"
    
        "\tedge ["
        "color = \"#2F4858\", "
        "fontcolor = \"#2F4858\", "
        "penwidth = 2, "
        "arrowsize = 0.6"
        "];\n\n");
}

void WriteMathTree(FILE *file, const Tree_lang_t *tree)
{
    fprintf(file, "\n\tnode [fillcolor = \"#78a5728b\"]\n");
    WriteMathNodes(file, tree);
    fprintf(file, "\n");
    
    WriteMathTreeChain(file, tree);
}

void WriteMathNodes(FILE *file, const Tree_lang_t *tree)
{
    if(tree == NULL)
        return;
    
    switch(tree->type)
    {
        case num:
            fprintf(file, "\t%lli [label = \"{<type> NUM | <value> %lg}\", color = \"#a33030\"]\n", (long long int)tree, tree->val.num);
            break;

        case var:
        {
            double GOLDEN_DEG = 137.50776405003785;
            double t = tree->val.var * GOLDEN_DEG * M_PI / 180.0;
            uint32_t color =  ((uint32_t)(127.5 * (1 + sin(2 * M_PI * t + 0.0))) << 16)
                            | ((uint32_t)(127.5 * (1 + sin(2 * M_PI * t + 2.1))) <<  8)
                            | ((uint32_t)(127.5 * (1 + sin(2 * M_PI * t + 4.2))));
            fprintf(file, "\t%lli [label = \"{<type> VAR | <value> %c}\", color = \"#ffffff\", fontcolor = \"#%06x\"]\n", (long long int)tree, 'a' + tree->val.var, color);
            break;
        }

        case op:
        {
            const char *op_name = GetOpName(tree->val.op);
            fprintf(file, "\t%lli [label = \"{<type> OP  | <value> %s}\", color = \"#18afeb\"]\n", (long long int)tree, op_name);
            break;
        }

        default:
            break;
    }
    WriteMathNodes(file, tree->left);
    WriteMathNodes(file, tree->right);
}

const char *GetOpName(Operations operation)
{
    switch(operation)
    {
        #define X_MACRO(name, program_form, argc)\
        case op_##name:\
            return STR(name);

        OP_LIST(X_MACRO)
        #undef X_MACRO

        default:
            printf("Invalid operation in GetOpName%i\n", operation);
            return NULL;
    }
}

void WriteMathTreeChain(FILE *file, const Tree_lang_t *tree)
{
    if(tree == NULL || (tree->left == NULL && tree->right == NULL))
        return;

    if(tree->left != NULL)
        fprintf(file, "\t%lli -> %lli\n", (long long int)tree, (long long int)tree->left);

    if(tree->right != NULL)
        fprintf(file, "\t%lli -> %lli\n", (long long int)tree, (long long int)tree->right);

    WriteMathTreeChain(file, tree->left);
    WriteMathTreeChain(file, tree->right);
}

void CompileDotFile(char *inputFile, char *outputFile)
{
    char command[512];

    int len = snprintf(command, sizeof(command),
        ".\\Graphviz\\bin\\dot.exe "
        "-Tsvg %s "
        "-o %s",
        inputFile, outputFile);

    if (len < 0 || (size_t)len >= sizeof(command))
        yaiwarning(0, "Invalid len of command");

    int result = system(command);

    if (result != 0)
        yaiwarning(0, "Graphviz error!\n");
}

void MkHTMLFileList(char *htmlFileName, char *imageFileName)
{
    yaissert(htmlFileName != NULL);
    yaissert(imageFileName != NULL);

    char open_mode[] = "w";
    FILE *file = safe_fopen(htmlFileName, open_mode);

    fprintf(file,
        "<!DOCTYPE html>\n"
        "<html lang=\"ru\">\n"
        "<head>\n"
        "    <meta charset=\"UTF-8\">\n"
        "    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
        "    <title>Tree_lang_t visualization</title>\n"
        "    <style>\n"
        "        body {\n"
        "            background-color: #5B8298;\n"
        "            display: flex;\n"
        "            justify-content: center;\n"
        "            align-items: center;\n"
        "            min-height: 100vh;\n"
        "            margin: 0;\n"
        "        }\n"
        "        img {\n"
        "            max-width: 95%%;\n"
        "            max-height: 95vh;\n"
        "            object-fit: contain;\n"
        "        }\n"
        "    </style>\n"
        "</head>\n"
        "<body>\n"
        "    <img src=\"%s\" alt=\"Tree_lang_t visualization\">\n"
        "</body>\n"
        "</html>\n",
        imageFileName
    );

    fclose(file);
}