#include "lexer.h"
#include "../errors.h"
#include "code.h"
#include "token.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../colors.h"

#define _TOKEN stream[count]

int parse_line(struct token *stream, struct code_line code)
{

	char *ptr = (char *)code.line;
	char *end = NULL;
	size_t count = 0;

	for (int i = 0; i < code.len;) {
		_TOKEN.col = i + 1;
		_TOKEN.line = code.num;

		if (isdigit(ptr[i])) {
			_TOKEN.data = strtod(&ptr[i], &end);
			_TOKEN.type = TOK_NUMBER;
			i += end - &ptr[i];
		} else if (ptr[i] == '+') {
			_TOKEN.data = ptr[i];
			_TOKEN.type = TOK_SUM;
			i++;
		} else if (ptr[i] == '-') {
			_TOKEN.data = ptr[i];
			_TOKEN.type = TOK_SUB;
			i++;
		} else if (ptr[i] == '*') {
			_TOKEN.data = ptr[i];
			_TOKEN.type = TOK_MUL;
			i++;
		} else if (ptr[i] == '/') {
			_TOKEN.data = ptr[i];
			_TOKEN.type = TOK_DIV;
			i++;
		} else if (ptr[i] == ';') {
			_TOKEN.data = ptr[i];
			_TOKEN.type = TOK_ENDL;
			i++;
		} else if (ptr[i] == ' ' ||
			   ptr[i] == '\n') { //NOTE: IDK IF THIS GUT
			i++;
		} else {
			printf(COLOR_RED "Lexic error: undefined '%c' "
					 "symbol\n" COLOR_RESET,
			       ptr[i]);
			return EUNTOK;
		}
		count++;
	}

	_TOKEN.data = -1;
	_TOKEN.type = TOK_EOF;
	_TOKEN.col = code.len + 1;
	_TOKEN.line = code.num;

	return 0;
}
