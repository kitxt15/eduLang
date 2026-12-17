#include <stdio.h>
#include <string.h>
#include "instream/instream.h"
#include "instream/lexer.h"
#include "instream/token.h"
#include "log.h"

#include "parser/ast.h"
#include "parser/parser.h"

#include "translator/translator.h"

#include "../eduVirtualMachine/asm.h"
#include "../eduVirtualMachine/processor.h"

int main()
{

	//INSTREAM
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

	//PARSER
	int p = 0;
	struct ast ast = {};
	ast.head = parse_programm(&p, &stream);
	dump_ast_to_svg(&ast, "dump/dump.dot", "dump/dump.svg");
	svg_to_markdown("dump/dump.md", "dump.svg", "Test", "w");
	// dump_ast_to_mermaid(&ast, "mermaid_dump.md");

	//TRANSLATOR

	const char *asm_fn = "my_program";
	compile_ast(&ast, asm_fn);

	//PROCESSOR
	asm_f(asm_fn, "out_asm");
	run_cpu("out_asm");
}
