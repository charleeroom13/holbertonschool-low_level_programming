#include <stdlib.h>
#include "lists.h"

/**
 * add_dnodeint - adds a new node at the beginning of a dlistint_t list
 * @head: address of the pointer to the first node
 * @n: number to store in the new node
 *
 * Return: address of the new node, or NULL if it failed
 */

dlistint_t *add_dnodeint(dlistint_t **head, const int n)
{
	/* new will point at node we are about to build */
	dlistint_t *new;

	/* a NULL head means there is no list pointer to update */
	if (head == NULL)
		return (NULL);

	new = malloc(sizeof(dlistint_t));

	if (new == NULL)
		return (NULL);

	new->n = n; /* store number in new node */

	/* new will be first, so nothing sits behind it */
	new->prev = NULL;

	/* new looks forward to old first node (NULL if list is empty) */
	new->next = *head;

	/* only if an old first node exists, make it look back at new */
	if (*head != NULL)
		(*head)->prev = new;

	/* move caller's head pointer onto new */
	*head = new;

	/* hand back address of new node */
	return (new);
}
