#include "lists.h"

/**
 * sum_dlistint - returns the sum of all the data (n) of a dlistint_t list
 * @head: pointer to the first node
 *
 * Return: sum of all the n values, or 0 if the list is empty
 */

int sum_dlistint(dlistint_t *head)
{
	/* sum starts at 0, so an empty list returns 0 */
	int sum = 0;

	while (head != NULL)
	{
		/* += adds the right side onto sum: sum = sum + head->n */
		sum += head->n;

		/* move to next node, like scanning next item */
		head = head->next;
	}

	return (sum);
}

/**
 * Compact version:
 * for (; head != NULL; head = head->next)
 * 	sum += head->n;
 * return (sum);
 */
