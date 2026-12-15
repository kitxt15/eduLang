#include "token.h"
#include <stdio.h>

struct token* lexic_analysis(char* code);

struct token* parse_tokens(char* code);
struct token* simplify_tokens(struct token* tokens);
