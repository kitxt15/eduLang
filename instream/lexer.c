#include "lexer.h"
#include "../errors.h"
#include "code.h"
#include "token.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../colors.h"

#define _TKNS stream

int parse_line(struct token *stream, struct code_line code)
{

	char *ptr = (char *)code.line;
	char *end = NULL;
	size_t count = 0;

	for (int i = 0; i < code.len;) {
		_TKNS[count].col = i + 1;
		_TKNS[count].line = code.num;

		if (isdigit(ptr[i])) {
			_TKNS[count].data = strtod(&ptr[i], &end);
			_TKNS[count].type = TOK_NUMBER;
			i += end - &ptr[i];
		} else if (ptr[i] == '+') {
			_TKNS[count].data = ptr[i];
			_TKNS[count].type = TOK_SUM;
			i++;
		} else if (ptr[i] == '-') {
			_TKNS[count].data = ptr[i];
			_TKNS[count].type = TOK_SUB;
			i++;
		} else if (ptr[i] == '*') {
			_TKNS[count].data = ptr[i];
			_TKNS[count].type = TOK_MUL;
			i++;
		} else if (ptr[i] == '/') {
			_TKNS[count].data = ptr[i];
			_TKNS[count].type = TOK_DIV;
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
	return 0;
}
