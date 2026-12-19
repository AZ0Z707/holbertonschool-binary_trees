#include "binary_trees.h"

/**
 * binary_tree_rotate_right - Rotates a tree to the right
 * @tree: Root of the tree
 *
 * Return: The new root, or NULL if there is no left child to move up
 */
binary_tree_t *binary_tree_rotate_right(binary_tree_t *tree)
{
	binary_tree_t *up, *middle, *above;

	if (!tree || !tree->left)
		return (NULL);

	up = tree->left;
	middle = up->right;
	above = tree->parent;

	/* 1. the old root goes down */
	up->right = tree;
	tree->parent = up;

	/* 2. the middle part changes sides */
	tree->left = middle;
	if (middle)
		middle->parent = tree;

	/* 3. the new root takes the old place */
	up->parent = above;
	if (above && above->left == tree)
		above->left = up;
	else if (above)
		above->right = up;

	return (up);
}
