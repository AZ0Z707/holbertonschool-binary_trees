#include "binary_trees.h"

/**
 * add_nodes - Adds the number of nodes of a heap to a counter
 * @heap: Root of the heap
 * @counter: Address of the counter
 */
static void add_nodes(const heap_t *heap, size_t *counter)
{
	if (heap)
	{
		*counter += 1;
		add_nodes(heap->left, counter);
		add_nodes(heap->right, counter);
	}
}

/**
 * heap_to_sorted_array - Empties a heap into an array, biggest value first
 * @heap: Root of the heap
 * @size: Address where the size of the array is stored
 *
 * Return: The sorted array, or NULL on failure
 */
int *heap_to_sorted_array(heap_t *heap, size_t *size)
{
	int *sorted, *next;

	*size = 0;
	add_nodes(heap, size);

	sorted = heap ? malloc(*size * sizeof(*sorted)) : NULL;
	if (!sorted)
		return (NULL);

	for (next = sorted; heap; next++)
		*next = heap_extract(&heap);

	return (sorted);
}
