#include "binary_trees.h"

/**
 * total_nodes - Counts the nodes in a tree
 * @tree: Root of the tree
 *
 * Return: Number of nodes
 */
size_t total_nodes(const binary_tree_t *tree)
{
	if (!tree)
		return (0);

	return (total_nodes(tree->left) + total_nodes(tree->right) + 1);
}

/**
 * binary_tree_levelorder - Visits a tree level by level with a queue
 * @tree: Root of the tree
 * @func: Function that receives the value of each node
 */
void binary_tree_levelorder(const binary_tree_t *tree, void (*func)(int))
{
	const binary_tree_t **queue, *node;
	size_t front = 0, back = 0;

	if (!tree || !func)
		return;

	queue = malloc(total_nodes(tree) * sizeof(*queue));
	if (!queue)
		return;

	queue[back++] = tree;
	while (front < back)
	{
		node = queue[front++];
		func(node->n);

		if (node->left)
			queue[back++] = node->left;
		if (node->right)
			queue[back++] = node->right;
	}

	free(queue);
}
