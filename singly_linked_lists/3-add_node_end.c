#include <stdlib.h>
#include <string.h>
#include "lists.h"

/**
 * add_node_end - adds new node at end of a list_t list
 * @head: address of head pointer
 * @str: string to copy into new node
 *
 * Return: address of new node, or NULL if it failed
 */

list_t *add_node_end(list_t **head, const char *str)
{
	list_t *new;
	list_t *current;
	char *copy;
	unsigned int len;

	new = malloc(sizeof(list_t));
	if (new == NULL)
		return (NULL);

	copy = strdup(str);
	if (copy == NULL)
	{
		free(new);
		return (NULL);
	}

	len = 0;
	while (str[len] != '\0')
		len = len + 1;

	new->str = copy;
	new->len = len;
	new->next = NULL; /* new node is last, nothing comes after it */

	if (*head == NULL) /* in empty list, new node becomes first */
	{
		*head = new;
	}
	else
	{
		/* walker starts at front, head itself never moves */
		current = *head;
		while (current->next != NULL)
			current = current->next;
		current->next = new;
	}

	return (new);
}
