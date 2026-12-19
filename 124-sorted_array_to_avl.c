#include "binary_trees.h"

/**
 * fill_place - Puts the middle value in a place, then does the same below it
 * @place: Address of the pointer to fill
 * @parent: Node that owns that pointer
 * @from: Pointer to the first value to use
 * @to: Pointer just after the last value to use
 */
static void fill_place(avl_t **place, avl_t *parent, int *from, int *to)
{
	int *middle;

	if (from >= to)
		return;

	middle = from + (to - from - 1) / 2;
	*place = binary_tree_node(parent, *middle);

	if (*place)
	{
		fill_place(&(*place)->left, *place, from, middle);
		fill_place(&(*place)->right, *place, middle + 1, to);
	}
}

/**
 * sorted_array_to_avl - Turns a sorted array into an AVL tree, no rotations
 * @array: Sorted values without duplicates
 * @size: How many values there are
 *
 * Return: The root of the tree, or NULL on failure
 */
avl_t *sorted_array_to_avl(int *array, size_t size)
{
	avl_t *tree = NULL;

	if (array)
		fill_place(&tree, NULL, array, array + size);

	return (tree);
}
