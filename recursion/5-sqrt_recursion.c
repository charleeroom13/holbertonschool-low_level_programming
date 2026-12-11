#include "main.h"

/**
 * _sqrt_recursion - returns the natural square root of a number
 * @n: number to find the root of
 *
 * Return: the root, or -1 if there is none
 */
int _sqrt_recursion(int n)
{
	/* negative numbers have no natural root */
	if (n < 0)
		return (-1);

	/* 0 times 0 is 0 */
	/* helper divides by guess, so it can't use 0 */
	if (n == 0)
		return (0);

	/* hand over to helper, first guess is 1 */
	return (find_root(n, 1));
}

/**
 * find_root - tries guesses until one fits or is too big
 * @n: number to find the root of, above 0
 * @guess: number being tried
 *
 * Return: the root, or -1 if there is none
 */
int find_root(int n, int guess)
{
	/* holds guess times itself */
	int square;

	/* what: base case 1, guess is too big */
	/* how: / divides and drops the remainder */
	/* why: same test as guess * guess > n, but */
	/* numbers can't grow too big for an int */
	if (guess > n / guess)
		return (-1);

	square = guess * guess;

	/* base case 2, this guess is root */
	if (square == n)
		return (guess);

	/* recursive case, try next number */
	return (find_root(n, guess + 1));
}
