#include <stdlib.h>
#include "lists.h"

/**
 * free_list - frees a list_t list
 * @head: pointer to first node
 * /

 /*
 * Compact version:
 * list_t *next;
 * while (head != NULL)
 * {
 * next = head->next;
 * free(head->str);
 * free(head);
 * head = next;
 * }
 */

void free_list(list_t *head)
{
	list_t *current;
	list_t *next_node;

	current = head;

	while (current != NULL)
	{

		next_node = current->next;

		free(current->str);
		free(current);
		current = next_node;
	}
}

/*
 * current = head: start at the first node.
 * next_node = current->next:
 * must come first bc we can't read a node after freeing it.
 * free(current->str): the string has its own space.
 * Freeing the node first loses its address and causes a leak.
 * free(current): gives back the node.
 * current = next_node: move to the saved node.
 * head here is a copy, so main's pointer still holds old address.
 * (that's why main sets head = NULL)
 */
