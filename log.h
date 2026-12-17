#include "instream/token.h"
#include "parser/ast.h"
#include <stdio.h>

void print_tokens(struct token_array *tokens);

void dump_ast_to_svg(struct ast *ast, char *filename_dot, char *filename_svg);

void dump_node_to_svg(struct node* node, FILE* fp);

void svg_to_markdown(char *path_md, char *path_dot, char *header, char *mode);
