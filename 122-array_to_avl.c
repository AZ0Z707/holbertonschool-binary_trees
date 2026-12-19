#include "binary_trees.h"

/**
 * array_to_avl - Turns an array into an AVL tree
 * @array: Values to insert, in order
 * @size: How many values there are
 *
 * Return: The root of the AVL tree, or NULL on failure
 */
avl_t *array_to_avl(int *array, size_t size)
{
	avl_t *tree = NULL;

	while (array && size--)
		avl_insert(&tree, *array++);

	return (tree);
}
