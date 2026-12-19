#include "binary_trees.h"

/**
 * take_smallest - Takes the smallest node out of a subtree without freeing it
 * @place: Address of the pointer to the subtree
 *
 * Return: The node that was taken out
 */
bst_t *take_smallest(bst_t **place)
{
	bst_t *small;

	while ((*place)->left)
		place = &(*place)->left;

	small = *place;
	*place = small->right;
	if (small->right)
		small->right->parent = small->parent;

	return (small);
}

/**
 * remove_at - Frees a node and puts the right node in its place
 * @place: Address of the pointer to the node to remove
 */
void remove_at(bst_t **place)
{
	bst_t *old = *place, *new;

	if (old->left && old->right)
	{
		new = take_smallest(&old->right);
		new->left = old->left;
		new->left->parent = new;
		new->right = old->right;
		if (new->right)
			new->right->parent = new;
	}
	else
		new = old->left ? old->left : old->right;

	if (new)
		new->parent = old->parent;
	*place = new;
	free(old);
}

/**
 * bst_remove - Removes a value from a BST
 * @root: Root of the BST
 * @value: Value to remove
 *
 * Return: The root of the BST after the removal
 */
bst_t *bst_remove(bst_t *root, int value)
{
	bst_t **place = &root;

	while (*place && (*place)->n != value)
	{
		if (value < (*place)->n)
			place = &(*place)->left;
		else
			place = &(*place)->right;
	}

	if (*place)
		remove_at(place);

	return (root);
}
