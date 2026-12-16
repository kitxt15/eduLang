#include <stdio.h>
#include "instream/token.h"

#define _FORSIZE(T, X, Y)                                                      \
	printf(T);                                                             \
	for (size_t i = 0; i < tokens->size; i++) {                            \
		printf(X, Y);                                                  \
	}                                                                      \
	printf("\n");

void print_tokens(struct token_array *tokens)
{
	_FORSIZE("INDX: ", "| [%.2zu] |", i);
	_FORSIZE("TYPE: ", "| [%.2d] |", tokens->tokens[i].type);
	_FORSIZE("DATA: ", "| [%.2d] |", tokens->tokens[i].data);
	_FORSIZE("LINE: ", "| [%.2zu] |", tokens->tokens[i].line);
	_FORSIZE("COLN: ", "| [%.2zu] |", tokens->tokens[i].col);
}
