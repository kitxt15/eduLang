#include "translator.h"
#include <stdio.h>

#define _PUSH(X) emit_command_arg("PUSH", X, fp)
#define _EMIT_A(X, Y) emit_command_arg(X, Y, fp)
#define _EMIT(X) emit_command(X, fp)

int compile_ast(struct ast *ast, const char *path)
{
	FILE *fp = fopen(path, "w");
	compile_node(ast->head, fp);
	_EMIT("OUT");
	_EMIT("HLT");
	fclose(fp);
	return 0;
}

int compile_node(struct node *node, FILE *fp)
{
	if (node->left) {
		compile_node(node->left, fp);
	}

	if (node->right) {
		compile_node(node->right, fp);
	}

	switch (node->type) {
	case AST_NUMBER: {
		_PUSH(node->data);
		break;
	}
	case AST_OPERATION: {

		switch (node->data) {
		case '+':
			_EMIT("ADD");
			break;
		case '-':
			_EMIT("SUB");
			break;
		case '*':
			_EMIT("MUL");
			break;
		case '/':
			_EMIT("DIV");
			break;
		}
		break;
	}

		return 0;
	}
}

void emit_command_arg(const char *command, int arg, FILE *fp)
{

	fprintf(fp, "%s %d\n", command, arg);
}

void emit_command(const char *command, FILE *fp)
{

	fprintf(fp, "%s\n", command);
}
