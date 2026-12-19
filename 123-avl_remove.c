#include "binary_trees.h"

/**
 * fix_balance - Rotates one subtree if one of its sides is too tall
 * @place: Address of the pointer to the subtree
 */
static void fix_balance(avl_t **place)
{
	avl_t *top = *place;
	int lean = binary_tree_balance(top);

	if (lean > 1)
	{
		if (binary_tree_balance(top->left) < 0)
			top->left = binary_tree_rotate_left(top->left);
		*place = binary_tree_rotate_right(top);
	}

	if (lean < -1)
	{
		if (binary_tree_balance(top->right) > 0)
			top->right = binary_tree_rotate_right(top->right);
		*place = binary_tree_rotate_left(top);
	}
}

/**
 * take_first - Takes the smallest node out of a subtree without freeing it
 * @place: Address of the pointer to the subtree
 *
 * Return: The node that was taken out
 */
static avl_t *take_first(avl_t **place)
{
	avl_t *first = *place;

	if (first->left)
	{
		first = take_first(&first->left);
		fix_balance(place);
		return (first);
	}

	*place = first->right;
	if (first->right)
		first->right->parent = first->parent;

	return (first);
}

/**
 * replace_top - Frees the top node of a subtree and fills its place
 * @place: Address of the pointer to the subtree
 */
static void replace_top(avl_t **place)
{
	avl_t *old = *place, *new = old->left ? old->left : old->right;

	if (old->left && old->right)
	{
		new = take_first(&old->right);
		new->left = old->left;
		new->right = old->right;
		new->left->parent = new;
		if (new->right)
			new->right->parent = new;
	}

	if (new)
		new->parent = old->parent;
	*place = new;
	free(old);
}

/**
 * remove_and_fix - Removes a value, then fixes every node on the way back
 * @place: Address of the pointer to the current subtree
 * @value: Value to remove
 */
static void remove_and_fix(avl_t **place, int value)
{
	if (!*place)
		return;

	if (value < (*place)->n)
		remove_and_fix(&(*place)->left, value);
	else if (value > (*place)->n)
		remove_and_fix(&(*place)->right, value);
	else
		replace_top(place);

	if (*place)
		fix_balance(place);
}

/**
 * avl_remove - Removes a value from an AVL tree
 * @root: Root of the tree
 * @value: Value to remove
 *
 * Return: The root of the tree after removing and rebalancing
 */
avl_t *avl_remove(avl_t *root, int value)
{
	remove_and_fix(&root, value);

	return (root);
}
