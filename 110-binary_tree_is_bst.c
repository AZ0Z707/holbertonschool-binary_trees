#include "binary_trees.h"

/**
 * is_increasing - Visits a tree in order and checks that values go up
 * @tree: Current node
 * @last: Address of the last node visited
 *
 * Return: 1 if every value is bigger than the one before it, 0 otherwise
 */
int is_increasing(const binary_tree_t *tree, const binary_tree_t **last)
{
	if (!tree)
		return (1);

	if (!is_increasing(tree->left, last))
		return (0);

	if (*last && (*last)->n >= tree->n)
		return (0);
	*last = tree;

	return (is_increasing(tree->right, last));
}

/**
 * binary_tree_is_bst - Checks if a tree follows the rules of a BST
 * @tree: Root of the tree
 *
 * Return: 1 if it is a BST, 0 if it isn't or if it is NULL
 */
int binary_tree_is_bst(const binary_tree_t *tree)
{
	const binary_tree_t *last = NULL;

	return (tree && is_increasing(tree, &last));
}
