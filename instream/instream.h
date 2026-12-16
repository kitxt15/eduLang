#include "lexer.h"
#include "token.h"
#include <sys/stat.h>
#include <stdio.h>
#include <errno.h>

int read_file(const char *path, char **buffer);
int get_file_size(const char *path, size_t *size);
size_t number_of_lines(const char *code);

struct token_array parse_per_line(const struct code *code);
