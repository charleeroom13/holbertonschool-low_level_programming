#include "main.h"

/**
 * is_prime_number - checks if a number is prime
 * @n: number to check
 *
 * Return: 1 if n is prime, otherwise 0
 */
int is_prime_number(int n)
{
	/* anything below 2 is never prime */
	if (n < 2)
		return (0);

	/* what: hand over to helper, first divisor is 2 */
	/* why: every number divides by 1, so skip it */
	return (check_divisor(n, 2));
}

/**
 * check_divisor - tests divisors one at a time
 * @n: number to check, 2 or more
 * @divisor: number being tried
 *
 * Return: 1 if n is prime, otherwise 0
 */
int check_divisor(int n, int divisor)
{
	int leftover; /* holds what is left after dividing */

	/* base case 1, no divisor was found */
	if (divisor > n / divisor)
		return (1);

	/* % (modulo) gives remainder */
	leftover = n % divisor;

	/* base case 2, it divides evenly, so not prime */
	if (leftover == 0)
		return (0);

	/* recursive case, try next divisor */
	return (check_divisor(n, divisor + 1));
}
