#pragma once
#include <stddef.h>

struct token {
	int type;
	int data;
	size_t col;
	size_t line;
};

struct token_array {
	struct token *tokens;
	size_t size;
};

enum token_type {
	TOK_IDENTIFIER,
	TOK_ASSIGN,
	TOK_SUM,
	TOK_SUB,
	TOK_NUMBER,
	TOK_MUL,
	TOK_DIV,
	TOK_ENDL,
	TOK_EOF
};
