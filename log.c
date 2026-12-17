#include "log.h"
#include "instream/token.h"
#include "parser/ast.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "dump_styles.h"

#define _FORSIZE(T, X, Y)                                                      \
	printf(T);                                                             \
	for (size_t i = 0; i < tokens->size; i++) {                            \
		printf(X, Y);                                                  \
	}                                                                      \
	printf("\n");

#define _NODE_GF(A, B, ...)                                                    \
	fprintf(fp, "n%zx [\n label=\"" A "\",\n " B "];\n",                   \
		(size_t)(intptr_t)node, ##__VA_ARGS__)

void print_tokens(struct token_array *tokens)
{
	_FORSIZE("INDX: ", "| [%.2zu] |", i);
	_FORSIZE("TYPE: ", "| [%.2d] |", tokens->tokens[i].type);
	_FORSIZE("DATA: ", "| [%.2d] |", tokens->tokens[i].data);
	_FORSIZE("LINE: ", "| [%.2zu] |", tokens->tokens[i].line);
	_FORSIZE("COLN: ", "| [%.2zu] |", tokens->tokens[i].col);
}

void dump_ast_to_svg(struct ast *ast, char *filename_dot, char *filename_svg)
{
	FILE *fp = fopen(filename_dot, "w");

	fputs("digraph structs {\n\
    graph [\n\
        rankdir=DT,\n\
        bgcolor=\"#11111b\",\n\
        pad=0.4,\n\
        nodesep=0.5,\n\
        ranksep=0.8,\n\
        splines=polyline\n\
        ];\n\
	\n\
    node [\n\
        shape=Mrecord,\n\
        style=filled,\n\
        fillcolor=\"#29243e\",\n\
        color=\"#cba6f7\",\n\
        fontcolor=\"#cdd6f4\",\n\
        fontname=\"JetBrains Mono\",\n\
        fontsize=13,\n\
        penwidth=1.8,\n\
        margin=\"0.18,0.12\"\n\
        ];\n\
	\n\
    edge [\n\
        color=\"#f9e2af\",\n\
        fontcolor=\"#f9e2af\",\n\
        fontname=\"JetBrains Mono\",\n\
        fontsize=11,\n\
        penwidth=2.0,\n\
        arrowsize=0.8\n\
        ];\n	",
	      fp);

	dump_node_to_svg(ast->head, fp);

	char *cmd = NULL;

	fputs("}\n", fp);
	fclose(fp);

	asprintf(&cmd, "dot -Tsvg %s -o %s", filename_dot, filename_svg);
	printf("%s", cmd);
	system(cmd);
	free(cmd);
}

void dump_node_to_svg(struct node *node, FILE *fp)
{
	if (node->left) {
		dump_node_to_svg(node->left, fp);
		fprintf(fp, "n%zx -> n%zx;\n", (size_t)(intptr_t)node,
			(size_t)(intptr_t)node->left);
	}

	if (node->right) {
		dump_node_to_svg(node->right, fp);
		fprintf(fp, "n%zx -> n%zx;\n", (size_t)(intptr_t)node,
			(size_t)(intptr_t)node->right);
	}

	switch (node->type) {
	case AST_NUMBER:
		_NODE_GF("{ NUMBER | { %d } }", STYLE_NUMBER, node->data);
		break;
	case AST_OPERATION:
		_NODE_GF("{ OPERATION | { %c } }", STYLE_OPERATOR, node->data);
		break;
	case AST_STATEMENT: {
		_NODE_GF("{ STATEMENT }", STYLE_STATEMENT);
		break;
	}
	}
}

void svg_to_markdown(char *path_md, char *path_svg, char *header, char *mode)
{
	FILE *fp_md = fopen(path_md, mode);
	// fputs(header, fp_md);
	fputs("\n", fp_md);
	fputs("![dump](", fp_md);
	fputs(path_svg, fp_md);
	fputs(")", fp_md);
	fclose(fp_md);
}
