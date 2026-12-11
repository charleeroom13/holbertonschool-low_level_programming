#include "main.h"

/**
 * factorial - returns the factorial of a number
 * @n: number to work on
 *
 * Return: factorial of n, or -1 if n is negative
 */
int factorial(int n)
{
	int smaller; /* holds factorial of number below n */

	/* what: error case, negatives have no factorial */
	/* why: must come first, or n - 1 never reaches 0 */
	if (n < 0)
		return (-1);

	/* what: base case, factorial of 0 is 1 */
	/* why: 1 is safe to multiply by; 0 would wipe it all */
	if (n == 0)
		return (1);

	/* recursive case, solve a smaller problem */
	smaller = factorial(n - 1);

	return (n * smaller);
}
