#include "binary_trees.h"

/**
 * steps_to_root - Counts how many parents a node has
 * @node: Node to start from
 *
 * Return: Number of parents above the node
 */
size_t steps_to_root(const binary_tree_t *node)
{
	size_t steps = 0;

	while (node && node->parent)
	{
		node = node->parent;
		steps++;
	}

	return (steps);
}

/**
 * binary_trees_ancestor - Finds the closest ancestor shared by two nodes
 * @first: First node
 * @second: Second node
 *
 * Return: The shared ancestor, or NULL if the nodes have none
 */
binary_tree_t *binary_trees_ancestor(const binary_tree_t *first,
				     const binary_tree_t *second)
{
	size_t a = steps_to_root(first), b = steps_to_root(second);

	if (!first || !second)
		return (NULL);

	/* bring both nodes to the same depth, then climb together */
	for (; a > b; a--)
		first = first->parent;
	for (; b > a; b--)
		second = second->parent;

	while (first != second)
	{
		first = first->parent;
		second = second->parent;
	}

	return ((binary_tree_t *)first);
}
