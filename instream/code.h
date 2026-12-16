#pragma once
#include <stddef.h>

struct code {
	const char *code;
	size_t len;
};

struct code_line {
	const char *line;
	size_t num;
	size_t len;
};
