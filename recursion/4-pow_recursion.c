#include "main.h"

/**
 * _pow_recursion - returns x raised to the power of y
 * @x: number to multiply
 * @y: how many times to multiply it
 *
 * Return: the result, or -1 if y is negative
 */
int _pow_recursion(int x, int y)
{
	int smaller; /* holds x raised to one power less */

	/* error case, negative y is not allowed */
	/* counting down from below 0 would never hit 0 */
	if (y < 0)
		return (-1);

	/* base case, anything to the power of 0 is 1 */
	if (y == 0)
		return (1);

	/* recursive case, x stays and y shrinks by 1 */
	smaller = _pow_recursion(x, y - 1);

	/* multiply by x once on the way back up */
	return (x * smaller);
}
