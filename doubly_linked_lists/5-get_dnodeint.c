#include "lists.h"

/**
 * get_dnodeint_at_index - returns the nth node of a dlistint_t list
 * @head: pointer to the first node
 * @index: index of the node, starting from 0
 *
 * Return: address of the node, or NULL if it does not exist
 */

dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	/* i counts nodes we have walked past, starting at index 0 */
	unsigned int i = 0;

	while (head != NULL)
	{
		/* the count matches index, so this is node we want */
		if (i == index)
			return (head);

		head = head->next; /* not yet, so step to next node */
		i++; /* one more node walked past */
	}

	return (NULL);
}

/**
 * Compact version:
 * unsigned int i;
 *
 * for (i = 0; head != NULL; i++, head = head->next)
 * 	if (i == index)
 * 		return (head);
 * return (NULL);
 */
