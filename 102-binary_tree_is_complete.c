#include "binary_trees.h"

/**
 * left_levels - Counts the levels on the left edge of a tree
 * @tree: Root of the tree
 *
 * Return: Number of levels
 */
size_t left_levels(const binary_tree_t *tree)
{
	size_t levels = 0;

	for (; tree; tree = tree->left)
		levels++;

	return (levels);
}

/**
 * has_no_gaps - Checks if a tree has every node on all its levels
 * @tree: Root of the tree
 * @levels: Number of levels the tree should have
 *
 * Return: 1 if nothing is missing, 0 otherwise
 */
int has_no_gaps(const binary_tree_t *tree, size_t levels)
{
	if (!tree || levels == 0)
		return (!tree && levels == 0);

	return (has_no_gaps(tree->left, levels - 1) &&
		has_no_gaps(tree->right, levels - 1));
}

/**
 * binary_tree_is_complete - Checks if only the end of the last level is empty
 * @tree: Root of the tree
 *
 * Return: 1 if the tree is complete, 0 if it isn't or if it is NULL
 */
int binary_tree_is_complete(const binary_tree_t *tree)
{
	size_t left, right;

	if (!tree)
		return (0);

	left = left_levels(tree->left);
	right = left_levels(tree->right);

	/* the last level ends in the right side */
	if (left == right)
		return (has_no_gaps(tree->left, left) &&
			(!tree->right || binary_tree_is_complete(tree->right)));

	/* the last level ends in the left side */
	if (left == right + 1)
		return (has_no_gaps(tree->right, right) &&
			binary_tree_is_complete(tree->left));

	return (0);
}
