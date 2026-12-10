#include <string.h>
#include "hash_tables.h"

/**
 * hash_table_get - retrieves a value associated with a key
 * @ht: the hash table to look into
 * @key: the key to look for
 *
 * Return: the value, or NULL if the key is not found
 */
char *hash_table_get(const hash_table_t *ht, const char *key)
{
	hash_node_t *node;
	unsigned long int index;

	/* refuse bad input: missing table or key */
	if (ht == NULL || ht->array == NULL || key == NULL)
		return (NULL);

	/* an empty key can never have been stored, so there's nothing to find */
	if (key[0] == '\0')
		return (NULL);

	/* ask key_index which slot this key lives in */
	index = key_index((const unsigned char *)key, ht->size);

	node = ht->array[index]; /* start at first node of that slot's chain */
	while (node != NULL)
	{
		/* strcmp gives 0 when both keys match, so return its value */
		if (strcmp(node->key, key) == 0)
			return (node->value);

		node = node->next; /* no match, so look at next node */
	}

	return (NULL); /* we ran off end of chain, so key is not here */
}
