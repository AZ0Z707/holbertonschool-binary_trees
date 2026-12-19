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
 * insert_and_fix - Inserts a value, then fixes every node on the way back
 * @place: Address of the pointer to the current subtree
 * @parent: Node that owns that pointer
 * @value: Value to insert
 *
 * Return: The new node, or NULL on failure or if the value exists
 */
static avl_t *insert_and_fix(avl_t **place, avl_t *parent, int value)
{
	avl_t *added = NULL;

	if (!*place)
	{
		*place = binary_tree_node(parent, value);
		return (*place);
	}

	if (value < (*place)->n)
		added = insert_and_fix(&(*place)->left, *place, value);
	else if (value > (*place)->n)
		added = insert_and_fix(&(*place)->right, *place, value);

	if (added)
		fix_balance(place);

	return (added);
}

/**
 * avl_insert - Adds a value to an AVL tree
 * @tree: Address of the root
 * @value: Value to add
 *
 * Return: The new node, or NULL on failure or if the value exists
 */
avl_t *avl_insert(avl_t **tree, int value)
{
	return (tree ? insert_and_fix(tree, NULL, value) : NULL);
}
