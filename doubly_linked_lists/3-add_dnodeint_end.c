#include <stdlib.h>
#include "lists.h"

/**
 * add_dnodeint_end - adds a new node at the end of a dlistint_t list
 * @head: address of the pointer to the first node
 * @n: number to store in the new node
 *
 * Return: address of the new node, or NULL if it failed
 */

dlistint_t *add_dnodeint_end(dlistint_t **head, const int n)
{
	/* new is node we build; last will walk to final node */
	dlistint_t *new;
	dlistint_t *last;

	/* a NULL head means there is no list pointer to use */
	if (head == NULL)
		return (NULL);

	new = malloc(sizeof(dlistint_t));
	if (new == NULL)
		return (NULL);

	new->n = n;
	new->next = NULL;

	/* empty list: new is the only node, so it becomes head */
	if (*head == NULL)
	{
		/* nothing is behind new; head points to it */
		new->prev = NULL;
		*head = new;
		return (new);
	}

	last = *head; /* start at first node */

	/* walk until last->next is NULL, so we stop ON last node */
	while (last->next != NULL)
		last = last->next;

	last->next = new; /* old last looks forward to new */
	new->prev = last; /* new looks back at old last */

	return (new); /* hand back address of new node */
}
