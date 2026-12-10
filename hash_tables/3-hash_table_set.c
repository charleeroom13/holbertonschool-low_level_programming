#include <stdlib.h> /* for malloc and free */
#include <string.h> /* for strdup and strcmp */
#include "hash_tables.h"

/**
 * update_value - replaces the value of an existing node
 * @node: the node to update
 * @value: the new value, will be duplicated
 *
 * Return: 1 on success, 0 on failure
 */
static int update_value(hash_node_t *node, const char *value)
{
	char *copy;

	/* strdup = String Duplicate: copies a string onto heap */
	/* caller may change or free their string later, so we keep a copy */
	copy = strdup(value);

	/* copy first, so a failed copy leaves old value untouched */
	if (copy == NULL)
		return (0);

	free(node->value);
	node->value = copy;

	return (1);
}

/**
 * new_node - creates a node holding copies of a key and a value
 * @key: the key
 * @value: the value
 *
 * Return: pointer to the new node, or NULL on failure
 */
static hash_node_t *new_node(const char *key, const char *value)
{
	hash_node_t *node;

	node = malloc(sizeof(hash_node_t)); /* reserves room for node */
	if (node == NULL)
		return (NULL);

	node->key = strdup(key);
	node->value = strdup(value);

	/* if either copy failed, undo everything so nothing leaks */
	if (node->key == NULL || node->value == NULL)
	{
		/* freeing a NULL pointer is safe, it just does nothing */
		free(node->key);
		free(node->value);
		free(node);
		return (NULL);
	}

	node->next = NULL;

	return (node);
}

/**
 * hash_table_set - adds or updates an element in a hash table
 * @ht: the hash table
 * @key: the key, can not be an empty string
 * @value: the value for the key, will be duplicated
 *
 * Return: 1 on success, 0 on failure
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	hash_node_t *node;
	unsigned long int index;

	/* refuse bad input: missing table, key or value */
	if (ht == NULL || ht->array == NULL || key == NULL || value == NULL)
		return (0);

	/* key[0] is '\0' when string is empty, and is not allowed */
	if (key[0] == '\0')
		return (0);

	/* ask key_index which slot this key belongs to */
	index = key_index((const unsigned char *)key, ht->size);

	/* walk chain in that slot to see if key is already there */
	node = ht->array[index];
	while (node != NULL)
	{
		/* strcmp = String Compare: gives 0 when both strings match */
		if (strcmp(node->key, key) == 0)
			return (update_value(node, value));
		node = node->next;
	}

	/* key is new, so build a node for it */
	node = new_node(key, value);
	if (node == NULL)
		return (0);

	/* new node points at old first node, then becomes first */
	node->next = ht->array[index];
	ht->array[index] = node;

	return (1);
}
