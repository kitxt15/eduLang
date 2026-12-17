#pragma once
#include <stdlib.h>

struct node {
	struct node *left;
	struct node *right;
	int type;
	int data;
};

struct ast {
	struct node *head;
};

enum types { AST_NUMBER, AST_OPERATION, AST_STATEMENT };

struct node *create_node(int data, int type, struct node *left,
			 struct node *right);
