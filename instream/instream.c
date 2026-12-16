#include "instream.h"
#include "../colors.h"
#include "token.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//TODO: FREE CALLOC
int read_file(const char *path, char **buffer)
{
	FILE *fp = fopen(path, "r");
	size_t file_size = 0;

	if (!path || !buffer)
		return -EINVAL;

	int ret = get_file_size(path, &file_size);
	if (ret < 0) {
		return ret;
	}

	*buffer = calloc(file_size + 1, 1);
	if (!*buffer) {
		return -ENOMEM;
	}

	fread(*buffer, 1, file_size, fp);
	fclose(fp);

	return 0;
}

int get_file_size(const char *path, size_t *size)
{
	if (!path || !size) {
		return -EINVAL;
	}

	struct stat baff = {};
	if (stat(path, &baff))
		return -ENOENT;

	*size = baff.st_size;
	return 0;
}

size_t number_of_lines(const char *code)
{
	size_t count = 0;
	for (int i = 0; i < strlen(code); i++) {
		if (code[i] == '\n')
			count++;
	}
	return count;
}

struct token_array parse_per_line(const struct code *code)
{
	size_t num_of_lines = number_of_lines(code->code);
	struct token_array stream = {.tokens = (struct token *)calloc(
					     code->len, sizeof(struct token)),
				     .size = code->len};
	char *ptr_start = (char *)code->code;
	char *ptr_end = ptr_start;
	size_t count = 0;
	ptrdiff_t len = 0;

	size_t written = 0;
	struct code_line code_line = {};

	while ((ptr_end = strchr(ptr_start, '\n'))) {
		printf(COLOR_GREEN "1)%s\n" COLOR_RESET, ptr_start);
		*ptr_end = '\0';

		code_line.line = ptr_start;
		code_line.len = ptr_end - ptr_start;
		code_line.num = count + 1;
		parse_line(stream.tokens + written, code_line);
		written += code_line.len;
		ptr_start = ptr_end + 1;
		printf(COLOR_GREEN "2%s\n" COLOR_RESET, ptr_start);
		count++;
	}

	if (*ptr_start != 0) {
		printf(COLOR_BLUE "%s" COLOR_RESET, ptr_start);
		parse_line(stream.tokens + written, code_line);
	}

	return stream;
}
