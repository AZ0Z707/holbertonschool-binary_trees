#include "binary_trees.h"

/**
 * bst_search - Looks for a value in a BST, one side at a time
 * @tree: Root of the BST
 * @value: Value to look for
 *
 * Return: The node that holds the value, or NULL if there is none
 */
bst_t *bst_search(const bst_t *tree, int value)
{
	if (!tree)
		return (NULL);
	if (value < tree->n)
		return (bst_search(tree->left, value));
	if (value > tree->n)
		return (bst_search(tree->right, value));

	return ((bst_t *)tree);
}
