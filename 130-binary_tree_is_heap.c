#include "binary_trees.h"

/**
 * total - Counts the nodes of a tree
 * @tree: Root of the tree
 *
 * Return: Number of nodes
 */
static size_t total(const binary_tree_t *tree)
{
	return (tree ? total(tree->left) + total(tree->right) + 1 : 0);
}

/**
 * add_child - Adds a child to the queue if it respects the heap rules
 * @queue: Queue of nodes
 * @back: Address of the index where the next node goes
 * @child: Child to add, or NULL if the place is empty
 * @gap: Address of a flag that says if an empty place was found before
 *
 * Return: 1 if the child is valid, 0 otherwise
 */
static int add_child(const binary_tree_t **queue, size_t *back,
		     const binary_tree_t *child, int *gap)
{
	const binary_tree_t *parent = queue[0];

	if (!child)
	{
		*gap = 1;
		return (1);
	}
	if (*gap || child->n > parent->n)
		return (0);

	queue[(*back)++] = child;

	return (1);
}

/**
 * binary_tree_is_heap - Visits a tree level by level to check the heap rules
 * @tree: Root of the tree
 *
 * Return: 1 if it is a Max Binary Heap, 0 if it isn't or if it is NULL
 */
int binary_tree_is_heap(const binary_tree_t *tree)
{
	const binary_tree_t **queue;
	size_t front, back = 1;
	int gap = 0, valid = 1;

	if (!tree)
		return (0);

	queue = malloc(total(tree) * sizeof(*queue));
	if (!queue)
		return (0);

	queue[0] = tree;
	for (front = 0; valid && front < back; front++)
	{
		/* back is counted from the current parent */
		back -= front;
		valid = add_child(queue + front, &back, queue[front]->left, &gap) &&
			add_child(queue + front, &back, queue[front]->right, &gap);
		back += front;
	}

	free(queue);

	return (valid);
}
