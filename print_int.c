#include "main.h"

/**
 * print_int - writes an integer to stdout
 * @n: integer to write
 *
 * Return: number of characters written
 */

int print_int(int n)
{
	/* the largest int has 10 digits, so 10 slots are enough */
	char box[10];

	/* unsigned = never negative, so -2147483648 can be flipped safely */
	unsigned int num;
	int pos;
	int count;

	count = 0;

	/* negative: write minus sign, then work with the positive */
	if (n < 0)
	{
		count += _putchar('-');

		/* 0 minus a number wraps around to its positive twin */
		num = 0 - (unsigned int)n;
	}
	else
		num = n;

	/* pos starts one past the last slot, so the first step lands on 9 */
	pos = 10;

	/* do-while runs once even for 0, so 0 still prints one digit */
	do {
		pos--;

		/* num % 10 = last digit; adding '0' turns 7 into char '7' */
		box[pos] = '0' + num % 10;

		/* num / 10 drops the last digit */
		num = num / 10;

	} while (num != 0);

	/* the box was filled from the right, so read it left to right */
	while (pos < 10)
	{
		count += _putchar(box[pos]);
		pos++;
	}
	return (count);
}
