#include "binary_trees.h"

/**
 * left_depth - Counts how many times we can go left
 * @tree: Node to start from
 *
 * Return: Number of nodes on the left edge
 */
static size_t left_depth(const heap_t *tree)
{
	return (tree ? left_depth(tree->left) + 1 : 0);
}

/**
 * last_place - Finds the pointer to the last node in level order
 * @place: Address of the pointer to the heap
 *
 * Return: Address of the pointer to the last node
 */
static heap_t **last_place(heap_t **place)
{
	heap_t *node = *place;

	if (!node->left)
		return (place);

	/* the last level reaches the right side only if it is as deep */
	if (left_depth(node->left) == left_depth(node->right))
		return (last_place(&node->right));

	return (last_place(&node->left));
}

/**
 * sink - Swaps a value with its biggest child until it is in order
 * @node: Node that holds the value
 */
static void sink(heap_t *node)
{
	heap_t *big = node;
	int swap;

	if (node->left && node->left->n > big->n)
		big = node->left;
	if (node->right && node->right->n > big->n)
		big = node->right;
	if (big == node)
		return;

	swap = node->n;
	node->n = big->n;
	big->n = swap;
	sink(big);
}

/**
 * heap_extract - Takes the biggest value out of a Max Binary Heap
 * @root: Address of the root
 *
 * Return: The value that was in the root, or 0 on failure
 */
int heap_extract(heap_t **root)
{
	heap_t **place, *last;
	int biggest;

	if (!root || !*root)
		return (0);

	biggest = (*root)->n;
	place = last_place(root);
	last = *place;
	(*root)->n = last->n;

	*place = NULL;
	free(last);

	if (*root)
		sink(*root);

	return (biggest);
}
