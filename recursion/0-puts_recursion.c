#include "main.h"

/**
 * _puts_recursion - prints a string, followed by a new line
 * @s: string to print
 */
void _puts_recursion(char *s)
{
	/* base case, checks for the end of string */
	/* '\0' (null terminator) marks where a string ends */
	/* why: without a stop, function calls itself forever */
	if (*s == '\0')
	{
		_putchar('\n');
		return;
	}

	_putchar(*s); /* print current character only */

	/* recursive case, function calls itself */
	/* why: string gets one shorter each call */
	_puts_recursion(s + 1);
}
