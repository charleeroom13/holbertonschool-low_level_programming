#include <stdlib.h>
#include "lists.h"

/**
 * delete_dnodeint_at_index - deletes the node at index of a dlistint_t list
 * @head: address of the pointer to the first node
 * @index: index of the node to delete, starting from 0
 *
 * Return: 1 if it succeeded, -1 if it failed
 */

int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
	dlistint_t *cur; /* walks to node to delete */
	unsigned int i; /* counts cur's hops */

	/* no list pointer, or an empty list: nothing to delete */
	if (head == NULL || *head == NULL)
		return (-1);

	cur = *head; /* start at first node, which is index 0 */

	/* hop index times so cur lands ON node to delete */
	for (i = 0; cur != NULL && i < index; i++)
		cur = cur->next;

	/* cur is NULL: index is too big, nothing to delete */
	if (cur == NULL)
		return (-1);

	/* a node sits behind cur: it now looks forward past cur */
	if (cur->prev != NULL)
		cur->prev->next = cur->next;

	/* nothing behind cur: cur was first, so head moves forward */
	else
		*head = cur->next;

	/* a node sits after cur: it now looks back past cur */
	if (cur->next != NULL)
		cur->next->prev = cur->prev;

	free(cur); /* gap is closed, so it's safe to free cur */

	return (1); /* 1 means it worked */
}
