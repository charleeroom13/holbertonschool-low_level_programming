#include "main.h"

/**
 * _strlen_recursion - returns the length of a string
 * @s: string to measure
 *
 * Return: number of characters before the null terminator
 */
int _strlen_recursion(char *s)
{
	int rest; /* holds length of everything after *s*/

	if (*s == '\0')
		return (0);

	/* ask next call to count the rest */
	rest = _strlen_recursion(s + 1);

	return (rest + 1);
}
