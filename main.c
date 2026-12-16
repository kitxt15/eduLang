#include <stdio.h>
#include <string.h>
#include "instream/instream.h"
#include "instream/lexer.h"
#include "log.h"
#include "instream/token.h"

int main()
{
	char *buffer = NULL;
	int ret = read_file("main.code", &buffer);
	if (ret < 0) {
		return ret;
	}
	printf("%s", buffer);

	struct code code = {};
	code.code = buffer;
	code.len = strlen(buffer); //FIXME

	struct token_array stream = parse_per_line(&code);
	// printf("%d", stream.tokens[4].data);
	print_tokens(&stream);
}
