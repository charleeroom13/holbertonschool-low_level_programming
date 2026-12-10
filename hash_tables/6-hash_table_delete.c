#include <stdlib.h>
#include "hash_tables.h"

/**
 * hash_table_delete - deletes a hash table
 * @ht: the hash table
 */
void hash_table_delete(hash_table_t *ht)
{
	hash_node_t *node;
	hash_node_t *next;
	unsigned long int i;

	/* nothing to delete if table is missing */
	if (ht == NULL)
		return;

	if (ht->array != NULL)
	{
		for (i = 0; i < ht->size; i++)
		{
			node = ht->array[i];
			while (node != NULL)
			{
				/* save next first: after free(node) it's gone */
				next = node->next;

				/* key and value were copies, so each needs a free */
				free(node->key);
				free(node->value);
				free(node);
				node = next;
			}
		}

		free(ht->array); /* free row of slots after freeing nodes */
	}

	free(ht); /* table goes last, because it holds array pointer */
}
