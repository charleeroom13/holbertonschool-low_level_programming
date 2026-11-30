#include <stdio.h> /* printf */
#include "lists.h"

/**
 * print_list - prints all elements of a list_t list
 * @h: pointer to first node
 *
 * Return: number of nodes
 * %u prints an unsigned number
 * %s prints a string
 */

size_t print_list(const list_t *h)
{
	const list_t *current;
	size_t count;

	current = h; /* h (head): starts at 1st node */
	count = 0;

	while (current != NULL)
	{
		if (current->str == NULL)
			printf("[0] (nil)\n");
		else
			printf("[%u] %s\n", current->len, current->str);

		count = count + 1;
		current = current->next;
	}

	return (count);
}
