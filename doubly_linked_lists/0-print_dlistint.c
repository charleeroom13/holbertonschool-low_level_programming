#include <stdio.h>
#include "lists.h"

/**
 * print_dlistint - prints all the elements of a dlistint_t list
 * @h: pointer to the first node
 *
 * Return: number of nodes
 */

size_t print_dlistint(const dlistint_t *h)
{
	/* size_t stands for size type, an unsigned type made for counts */
	/* count starts at 0 because we have not seen any node yet */
	size_t count = 0;

	/* NULL means no node, so loop ends after last node */
	while (h != NULL)
	{
		/* print format: %d prints an int */
		/* h->n reads number inside node h points to */
		printf("%d\n", h->n);

		/* count one more node, because we just printed one */
		count++;

		/* move h to next node, like stepping to next room */
		h = h->next;
	}
	/* hand back total so caller knows the size */
	return (count);
}
