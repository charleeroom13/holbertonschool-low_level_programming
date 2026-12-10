#include <stdlib.h>
#include <string.h>
#include "hash_tables.h"

int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	hash_node_t *node;
	unsigned long int index;

	if (ht == NULL || ht->array == NULL || key == NULL || value == NULL)
		return (0);
	if (key[0] == '\0')
		return (0);

	index = key_index((const unsigned char *)key, ht->size);

	for (node = ht->array[index]; node != NULL; node = node->next)
		if (strcmp(node->key, key) == 0)
			return (update_value(node, value));

	node = new_node(key, value);
	if (node == NULL)
		return (0);

	node->next = ht->array[index];
	ht->array[index] = node;

	return (1);
}
