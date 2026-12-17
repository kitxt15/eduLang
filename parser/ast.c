#include "ast.h"

struct node *create_node(int data, int type, struct node *left,
			 struct node *right)
{
	struct node *node = (struct node *)calloc(sizeof(struct node), 1);

	node->data = data;
	node->type = type;
	node->left = left;
	node->right = right;

	return node;
}
