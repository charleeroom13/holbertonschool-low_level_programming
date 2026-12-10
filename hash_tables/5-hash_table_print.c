#include <stdio.h>
#include "hash_tables.h"

/**
 * hash_table_print - prints a hash table
 * @ht: the hash table
 */
void hash_table_print(const hash_table_t *ht)
{
	hash_node_t *node;
	unsigned long int i;
	int first;

	/* nothing to print for a missing table, and void returns no value */
	if (ht == NULL || ht->array == NULL)
		return;

	printf("{");
	first = 1; /* first is 1 until we print our first pair */

	/* visit every slot in order, from 0 up to size - 1 */
	for (i = 0; i < ht->size; i++)
	{
		/* start at first node of this slot's chain (maybe NULL) */
		node = ht->array[i];
		while (node != NULL)
		{
			/* put ", " before every pair except the very first */
			if (first == 0)
				printf(", ");

			/* %s prints a string; quotes and colon are plain text */
			printf("'%s': '%s'", node->key, node->value);

			/* we have printed a pair, so next one needs a comma */
			first = 0;
			node = node->next;
		}
	}

	printf("}\n"); /* closing brace, then \n moves to a new line */
}
