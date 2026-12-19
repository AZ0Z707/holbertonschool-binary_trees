#include "binary_trees.h"

/**
 * binary_tree_rotate_left - Rotates a tree to the left
 * @tree: Root of the tree
 *
 * Return: The new root, or NULL if there is no right child to move up
 */
binary_tree_t *binary_tree_rotate_left(binary_tree_t *tree)
{
	binary_tree_t *up, *middle, *above;

	if (!tree || !tree->right)
		return (NULL);

	up = tree->right;
	middle = up->left;
	above = tree->parent;

	/* 1. the old root goes down */
	up->left = tree;
	tree->parent = up;

	/* 2. the middle part changes sides */
	tree->right = middle;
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
