#include "lexer.h"
#include <sys/stat.h>
#include <stdio.h>
#include <errno.h>

struct code_line {
	const char *line;
	const size_t len;
};

int read_file(const char *path, char **buffer);
int get_file_size(const char *path, size_t *size);

struct token **parse_per_line(const char *code);
