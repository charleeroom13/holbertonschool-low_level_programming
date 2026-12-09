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
	dlistint_t *new; /* new will point at node we are about to build */

	if (head == NULL) /* a NULL head means there is no list pointer to update */
		return (NULL);

	new = malloc(sizeof(dlistint_t));
	if (new == NULL)
		return (NULL);

	new->n = n; /* store number in new node */
	new->prev = NULL; /* new will be first, so nothing sits behind it */
	new->next = *head; /* new looks forward to old first node (NULL if list is empty) */

	if (*head != NULL) /* only if an old first node exists, make it look back at new */
		(*head)->prev = new;

	*head = new; /* move caller's head pointer onto new */

	return (new); /* hand back address of new node */
}
