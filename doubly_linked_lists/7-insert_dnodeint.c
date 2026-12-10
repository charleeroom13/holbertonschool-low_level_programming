#include <stdlib.h>
#include "lists.h"

/**
 * insert_dnodeint_at_index - inserts a new node at a given position
 * @h: address of the pointer to the first node
 * @idx: index where the new node goes, starting from 0
 * @n: number to store in the new node
 *
 * Return: address of the new node, or NULL if it failed
 */

dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *new; /* node we build */
	dlistint_t *cur; /* walks through list */
	unsigned int i; /* counts cur's hops */

	/* a NULL h means there is no list pointer to use */
	if (h == NULL)
		return (NULL);

	/* idx 0 is just "add at beginning". Task 2 does that */
	if (idx == 0)
		return (add_dnodeint(h, n));

	cur = *h; /* start at first node, which is index 0 */

	/* hop idx - 1 times so cur lands on node at index idx - 1 */
	for (i = 0; cur != NULL && i < idx - 1; i++)
		cur = cur->next;

	/* cur is NULL: list is too short, so add nothing */
	if (cur == NULL)
		return (NULL);

	/* cur is last node, so idx is the end. Task 3 does that */
	if (cur->next == NULL)
		return (add_dnodeint_end(h, n));

	new = malloc(sizeof(dlistint_t));
	if (new == NULL)
		return (NULL);

	new->n = n; /* store number in new node */
	new->prev = cur; /* new looks back at cur */
	new->next = cur->next; /* new looks forward at node that followed cur */
	cur->next->prev = new; /* that following node now looks back at new */
	cur->next = new; /* cur looks forward at new, it hides old next */

	return (new); /* hand back address of new node */
}
