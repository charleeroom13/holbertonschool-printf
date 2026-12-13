#include "main.h"
#include <stdio.h>

/**
 * print_int - prints a signed integer
 * @args: pointer to user's arguments
 *
 * Return: number of bytes written
 */
int print_int(va_list *args)
{
	long num;
	int count;
	char digit;
	int divisor;

	count = 0;
	divisor = 1;

	num = va_arg(*args, int);

	if (num < 0)
	{
		if (write(1, "-", 1) != 1)
		{
			return (-1);
		}
		count++;
		num = -num;
	}

	while (num / divisor >= 10)
	{
		divisor = divisor * 10;
	}

	while (divisor != 0)
	{
		digit = (num / divisor) + '0';

		if (write(1, &digit, 1) != 1)
		{
			return (-1);
		}

		count++;
		num = num % divisor;
		divisor = divisor / 10;
	}

	return (count);
}
