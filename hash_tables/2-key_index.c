#include "hash_tables.h"

/**
 * key_index - gives the index of a key
 * @key: the key
 * @size: size of the array of the hash table
 *
 * Return: index where the key/value pair should be stored
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	unsigned long int hash;
	unsigned long int index;

	/* turn key into a big number with djb2 function */
	hash = hash_djb2(key);

	/* % is modulo: it gives remainder after dividing */
	/* remainder is always from 0 to size - 1, so it fits array */
	index = hash % size;

	return (index);
}

/* Compact version: return (hash_djb2(key) % size); */
