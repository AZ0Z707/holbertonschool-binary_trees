#include "binary_trees.h"

/**
 * array_to_heap - Turns an array into a Max Binary Heap
 * @array: Values to insert, in order
 * @size: How many values there are
 *
 * Return: The root of the heap, or NULL on failure
 */
heap_t *array_to_heap(int *array, size_t size)
{
	heap_t *tree = NULL;

	while (array && size--)
		heap_insert(&tree, *array++);

	return (tree);
}
