#include "binary_trees.h"

/**
 * levels - Counts the levels of a tree
 * @tree: Root of the tree
 *
 * Return: Number of levels
 */
static int levels(const binary_tree_t *tree)
{
	int left = tree ? levels(tree->left) : 0;
	int right = tree ? levels(tree->right) : 0;

	if (!tree)
		return (0);

	return (left > right ? left + 1 : right + 1);
}

/**
 * is_balanced - Checks that no node leans by more than one level
 * @tree: Root of the tree
 *
 * Return: 1 if the tree is balanced, 0 otherwise
 */
static int is_balanced(const binary_tree_t *tree)
{
	if (!tree)
		return (1);

	return (abs(levels(tree->left) - levels(tree->right)) <= 1 &&
		is_balanced(tree->left) && is_balanced(tree->right));
}

/**
 * is_sorted - Visits a tree in order and checks that values go up
 * @tree: Current node
 * @last: Address of the last node visited
 *
 * Return: 1 if the values are sorted, 0 otherwise
 */
static int is_sorted(const binary_tree_t *tree, const binary_tree_t **last)
{
	const binary_tree_t *before;

	if (!tree)
		return (1);
	if (!is_sorted(tree->left, last))
		return (0);

	before = *last;
	*last = tree;

	return ((!before || before->n < tree->n) && is_sorted(tree->right, last));
}

/**
 * binary_tree_is_avl - Checks if a tree is sorted and balanced
 * @tree: Root of the tree
 *
 * Return: 1 if it is an AVL tree, 0 if it isn't or if it is NULL
 */
int binary_tree_is_avl(const binary_tree_t *tree)
{
	const binary_tree_t *last = NULL;

	return (tree && is_balanced(tree) && is_sorted(tree, &last));
}
