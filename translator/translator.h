#include "../parser/ast.h"
#include <stdio.h>

int compile_ast(struct ast *ast, const char *path);

int compile_node(struct node *node, FILE *fp);

void emit_command_arg(const char *command, int arg, FILE *fp);
void emit_command(const char *command, FILE *fp);
