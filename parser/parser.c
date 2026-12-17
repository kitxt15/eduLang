#include "parser.h"
#include "../colors.h"
#include "ast.h"

#define _T t->tokens[*p].type
#define _D t->tokens[*p].data
#define _NEW_NUM(X) create_node(X, AST_NUMBER, NULL, NULL)
#define _STMT(l, r) create_node(0, AST_STATEMENT, l, r);
#define _ADD(X, Y) create_node('+', AST_OPERATION, X, Y)
#define _SUB(X, Y) create_node('-', AST_OPERATION, X, Y)
#define _MUL(X, Y) create_node('*', AST_OPERATION, X, Y)
#define _DIV(X, Y) create_node('/', AST_OPERATION, X, Y)

struct node *parse_programm(int *p, struct token_array *t)
{
	if (_T != TOK_EOF) {
		struct node *res = _STMT(parse_grammar(p, t), NULL);

		res->right = parse_programm(p, t);

		return res;
	} else {
		return NULL;
	}
}

struct node *parse_grammar(int *p, struct token_array *t)
{
	struct node *res = parse_expression(p, t);

	if (_T != TOK_ENDL || _D != 59) {
		syntax_error();
	}
	(*p)++;

	return res;
}

struct node *parse_expression(int *p, struct token_array *t)
{
	struct node *node1 = parse_term(p, t);
	while ((_T == TOK_SUM && _D == '+') || (_T == TOK_SUB && _D == '-')) {
		int op = _D;
		(*p)++;
		struct node *node2 = parse_term(p, t);
		if (op == '+') {
			node1 = _ADD(node1, node2);
		} else {
			node1 = _SUB(node1, node2);
		}
	}
	return node1;
}

struct node *parse_term(int *p, struct token_array *t)
{

	struct node *node1 = parse_number(p, t);
	while ((_T == TOK_MUL && _D == '*') || (_T == TOK_DIV && _D == '/')) {
		int op = _D;
		(*p)++;
		struct node *node2 = parse_number(p, t);
		if (op == '*') {
			node1 = _MUL(node1, node2);
		} else {
			node1 = _DIV(node1, node2);
		}
	}
	return node1;
}

struct node *parse_number(int *p, struct token_array *t)
{

	if (_T == TOK_NUMBER) {
		struct node *node = _NEW_NUM(_D);
		(*p)++;
		return node;
	} else {
		syntax_error();
		abort();
	}
}

void syntax_error()
{
	printf(COLOR_RED "Syntax error: хз где\n" COLOR_RESET);
}
