#include "main.h"

/**
 * print_int - writes an integer to stdout
 * @n: integer to write
 *
 * Return: number of characters written
 */

 /**
  * Examples:
  * print_int(305);  prints: 305  	returns 3
  * print_int(-42);  prints: -42  	returns 3
  * print_int(0);    prints: 0    	returns 1
  * print_int(-2147483648); prints: -2147483648  returns 11
  */

int print_int(int n)
{
	char box[10]; /* largest int has 10 digits, so 10 slots are enough */
	unsigned int num; /* unsigned = never negative, so % 10 and / 10 work cleanly */
	int pos;
	int count;

	count = 0;

	if (n < 0) /* negative: write minus sign, then work with positive */
	{
		count += _putchar('-');

		/* 0 minus a number wraps around to its positive twin */
		/* for -42, the - is already written. This line gets the positive 42 */
		num = 0 - (unsigned int)n;
	}
	else
		num = n;

	pos = 10; /* pos starts one past last slot, so first step lands on 9 */

	/* do-while runs once even for 0, so 0 still prints one digit */
	/* with a normal while, 0 would skip loop and print nothing */
	do {
		pos--; /* lands on 9, moves left */
		box[pos] = '0' + num % 10; /* num % 10 = last digit; adding '0' turns 7 into char '7' */
		num = num / 10; /* num / 10 drops last digit */

	} while (num != 0);

	while (pos < 10) /* box was filled from the right, so read it left to right */
	{
		count += _putchar(box[pos]);
		pos++;
	}
	return (count);
}

/**
 * We write the minus first, then flip the number to positive, because
 * the digit math (% 10 and / 10) gives wrong digits for negative numbers,
 * and the minus has to come before the digits on the screen.
 *
 * In C, % keeps the sign of the number being divided. So -42 % 10 is -2, not 2
 * Then '0' + (-2) is code 48 - 2 = 46, which is ., not a digit.
 * Without the flip, -42 would print junk like -,.
 */
