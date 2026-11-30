#include <stdlib.h> /* malloc and free */
#include <string.h> /* strdup */
#include "lists.h"

/*
 * list_t **head: a double pointer...
 * ...lets this function change head in main.
 * *head: real head, holding first node's address.
 * strdup (string duplicate):
 * copies the string into new malloc'd space,
 * so the node owns its own copy.
 * Order: make box -> copy string ->
 * count -> fill box -> link -> move head.
 */

/**
 * add_node - adds new node at beginning of a list_t list
 * @head: address of head pointer
 * @str: string to copy into new node
 *
 * Return: address of new node, or NULL if it failed
 */

list_t *add_node(list_t **head, const char *str)
{
	list_t *new;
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
	new->next = *head;
	*head = new;

	return (new);
}
