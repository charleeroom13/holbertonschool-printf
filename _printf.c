#include "main.h"

/**
 * _putchar - writes one character to stdout
 * @c: character to write
 *
 * Return: 1 on success, -1 on error
 * fd: file descriptor
 */

int _putchar(char c)
{
	/* write(fd, address, bytes): fd 1 = screen, 1 byte from &c */
	/* it returns bytes written, so 1 = success, -1 = error */
	return (write(1, &c, 1));
}

/**
 * print_str - writes a string to stdout
 * @s: string to write
 *
 * Return: number of characters written
 */

int print_str(char *s)
{
	int count;
	int i;

	/* count = characters printed, i = position in string */
	count = 0;
	i = 0;

	/* NULL means no string, so show (null) like C library does */
	if (s == NULL)
		s = "(null)";

	/* '\0' is the null byte: it marks the end of every string */
	while (s[i] != '\0')
	{
		_putchar(s[i]);
		count++;
		i++;
	}
	return (count);
}

/**
 * print_arg - prints one conversion
 * @letter: letter found after the %
 * @args: pointer to the argument list
 *
 * Return: number of characters printed
 */

int print_arg(char letter, va_list *args)
{
	int count;

	/* va_arg = variable argument: takes next item from pile */
	/* *args = the list itself; char is widened to int in ... */
	if (letter == 'c')
		return (_putchar(va_arg(*args, int)));

	/* a string arrives as a pointer to its first character */
	if (letter == 's')
		return (print_str(va_arg(*args, char *)));

	/* %d and %i both mean a signed whole number in base 10 */
	if (letter == 'd' || letter == 'i')
		return (print_int(va_arg(*args, int)));

	/* %% uses no argument: it just prints one % */
	if (letter == '%')
		return (_putchar('%'));

	/* unknown letter: print % then the letter, as two separate steps */
	/* (one line like a() + b() could run in either order) */
	count = _putchar('%');
	count += _putchar(letter);
	return (count);
}

/**
 * _printf - prints output according to a format
 * @format: format string
 *
 * Return: number of characters printed, or -1 on error
 */

int _printf(const char *format, ...)
{
	/* va_list = variable argument list: the pile of extras behind ... */
	va_list args;
	int i;
	int count;

	/* no format string at all is an error */
	if (format == NULL)
		return (-1);
	i = 0;
	count = 0;

	/* va_start opens the pile; it needs the last named parameter */
	va_start(args, format);

	while (format[i] != '\0')
	{
		/* plain character: print it as it is */
		if (format[i] != '%')
			count += _putchar(format[i]);
		else
		{
			/* move past the % to look at the letter */
			i++;

			/* % at the very end is an error, like the C library */
			if (format[i] == '\0')
			{
				/* every va_start needs a va_end, even here */
				va_end(args);
				return (-1);
			}
			/* &args = address of the pile, so print_arg moves it */
			count += print_arg(format[i], &args);
		}
		i++;
	}
	/* va_end closes the pile */
	va_end(args);
	return (count);
}
