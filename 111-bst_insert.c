#include "binary_trees.h"

/**
 * insert_below - Goes down the tree until it finds an empty place
 * @place: Address of the pointer to check
 * @parent: Node that owns that pointer
 * @value: Value to insert
 *
 * Return: The new node, or NULL on failure or if the value exists
 */
bst_t *insert_below(bst_t **place, bst_t *parent, int value)
{
	if (!*place)
	{
		*place = binary_tree_node(parent, value);
		return (*place);
	}

	if (value < (*place)->n)
		return (insert_below(&(*place)->left, *place, value));
	if (value > (*place)->n)
		return (insert_below(&(*place)->right, *place, value));

	return (NULL);
}

/**
 * bst_insert - Adds a value to a BST
 * @tree: Address of the root
 * @value: Value to add
 *
 * Return: The new node, or NULL on failure or if the value exists
 */
bst_t *bst_insert(bst_t **tree, int value)
{
	return (tree ? insert_below(tree, NULL, value) : NULL);
}
