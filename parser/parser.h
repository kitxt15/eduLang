#pragma once
#include "../instream/token.h"
#include "ast.h"
#include <stdio.h>
struct parser {
	const struct token_array *tokens;
	size_t pos;
};

struct node *parse_programm(int *p, struct token_array *t);

struct node *parse_grammar(int *p, struct token_array *t);

struct node *parse_expression(int *p, struct token_array *t);

struct node *parse_term(int *p, struct token_array *t);

struct node *parse_number(int *p, struct token_array *t);

void syntax_error();
