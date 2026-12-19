#include "binary_trees.h"

/**
 * array_to_bst - Turns an array into a BST
 * @array: Values to insert, in order
 * @size: How many values there are
 *
 * Return: The root of the BST, or NULL on failure
 */
bst_t *array_to_bst(int *array, size_t size)
{
	bst_t *tree = NULL;

	while (array && size--)
		bst_insert(&tree, *array++);

	return (tree);
}
