#include <stdlib.h>
#include "lists.h"

/**
 * free_dlistint - frees a dlistint_t list
 * @head: pointer to the first node
 */

void free_dlistint(dlistint_t *head)
{
	/* tmp remembers next node before current one is freed */
	dlistint_t *tmp;

	/* NULL means no node, so loop ends after last node */
	while (head != NULL)
	{
		/* write down next address before demolishing this node */
		tmp = head->next;

		/* free hands this node's memory back to system */
		free(head);

		/* move on to the saved next node */
		head = tmp;
	}
}

/**
 * Compact version:
 * for (; head != NULL; head = tmp)
 * {
 * 	tmp = head->next;
 * 	free(head);
 * }
 */
