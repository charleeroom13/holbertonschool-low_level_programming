#include "lists.h"

/**
 * list_len - returns number of elements in a list_t list
 * @h: pointer to first node
 *
 * Return: number of elements
 */

size_t list_len(const list_t *h)
{
	const list_t *current;
	size_t count;

	current = h;
	count = 0;

	while (current != NULL)
	{
		count = count + 1;
		current = current->next;
	}

	return (count);
}

/**
 * Compact version:
 * size_t count;
 * for (count = 0; h != NULL; count++)
 * h = h->next;
 * return (count);
 */
