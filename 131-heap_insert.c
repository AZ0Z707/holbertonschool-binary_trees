#include "binary_trees.h"

/**
 * full_levels - Counts the levels of a tree if none of them has gaps
 * @tree: Root of a complete tree
 *
 * Return: Number of levels, or -1 if the last level isn't full
 */
static int full_levels(const heap_t *tree)
{
	const heap_t *left = tree, *right = tree;
	int count = 0;

	while (left && right)
	{
		left = left->left;
		right = right->right;
		count++;
	}

	return (left ? -1 : count);
}

/**
 * free_place - Finds the first empty place in level order
 * @place: Address of the pointer to the heap
 * @parent: Address where the owner of the empty place is stored
 *
 * Return: Address of the empty pointer
 */
static heap_t **free_place(heap_t **place, heap_t **parent)
{
	int left, right;

	while (*place)
	{
		*parent = *place;
		left = full_levels((*place)->left);
		right = full_levels((*place)->right);

		/* go left if it has gaps, or if both sides are equally full */
		if (left == -1 || left == right)
			place = &(*parent)->left;
		else
			place = &(*parent)->right;
	}

	return (place);
}

/**
 * move_up - Moves a value up while it is bigger than its parent
 * @node: Node that holds the value
 *
 * Return: The node where the value stops
 */
static heap_t *move_up(heap_t *node)
{
	heap_t *above = node->parent;
	int swap;

	if (!above || above->n >= node->n)
		return (node);

	swap = node->n;
	node->n = above->n;
	above->n = swap;

	return (move_up(above));
}

/**
 * heap_insert - Adds a value to a Max Binary Heap
 * @root: Address of the root
 * @value: Value to add
 *
 * Return: The node that holds the value, or NULL on failure
 */
heap_t *heap_insert(heap_t **root, int value)
{
	heap_t *parent = NULL, **place, *node;

	if (!root)
		return (NULL);

	node = malloc(sizeof(*node));
	if (!node)
		return (NULL);

	place = free_place(root, &parent);
	node->n = value;
	node->parent = parent;
	node->left = node->right = NULL;
	*place = node;

	return (move_up(node));
}
