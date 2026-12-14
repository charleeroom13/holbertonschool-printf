#include "main.h"

/**
 * _putchar - writes one character to stdout
 * @c: character to write
 *
 * Return: 1 on success, -1 on error
 */

 /**
  * Examples:
  * _putchar('A');   prints: A  	returns 1
  * _putchar('\n');  prints: newline  	returns 1
  * _putchar(0);     prints: nothing  	returns 1
  */

int _putchar(char c)
{
	/* write(fd, address, bytes): fd 1 = screen, 1 byte from &c */
	/* it returns bytes written, so 1 = success, -1 = error */
	return (write(1, &c, 1)); /* sends 1 byte, found at address of c, to file descriptor 1 (screen) */
}

/**
 * print_str - writes a string to stdout
 * @s: string to write
 *
 * Return: number of characters written
 */

 /**
  * Examples:
  * print_str("Hi");	prints: Hi	returns 2
  * print_str("");      prints nothing  returns 0
  * print_str(NULL);    prints: (null)  returns 6
  */

int print_str(char *s)
{
	int count;
	int i;

	count = 0; /* characters printed */
	i = 0; /* position in string */

	if (s == NULL) /* NULL means no string, so show (null) like C library does */
		s = "(null)"; /* swaps in text, so it never reads from a missing string */

	while (s[i] != '\0') /* '\0' is null byte, in itself is never written or counted */
	{
		_putchar(s[i]); /* writes current character */
		count++;
		i++;
	}
	return (count);
}

/**
 * print_arg - prints one conversion
 * @letter: letter found after %
 * @args: pointer to argument list
 *
 * Return: number of characters printed
 */

 /**
  * Examples:
  * print_arg('c', &args); next arg 'H'  -> prints: H	returns 1
  * print_arg('s', &args); next arg "Hi" -> prints: Hi	returns 2
  * print_arg('d', &args); next arg -42  -> prints: -42	returns 3
  * print_arg('%', &args); uses no arg   -> prints: %	returns 1
  * print_arg('z', &args); unknown   	 -> prints: %z	returns 2
  */

  int print_arg(char letter, va_list *args) /* va_list *args is a pointer to the pile of arguments */
{
	int count;

	/* va_arg = variable argument: takes next item from pile */
	/* *args = the pile itself */
	/* va_arg(*args, int) takes next item off pile and moves forward. Second part tells it what type to expect */

	/* _putchar the next int */
	/* %c reads an int, not a char, bc C widens a char to int when it travels through ... */
	if (letter == 'c')
		return (_putchar(va_arg(*args, int)));

	/* print_str the next char * */
	/* %s reads a char *, which is address of string's first character */
	if (letter == 's')
		return (print_str(va_arg(*args, char *)));

	/* print_int the next int */
	/* %d and %i both mean a signed whole number in base 10 */
	if (letter == 'd' || letter == 'i')
		return (print_int(va_arg(*args, int)));

	/* %% uses no argument: it just prints one % */
	if (letter == '%')
		return (_putchar('%'));

	/* run only when no if matched */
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

 /** Main function that ties everything together.
  * it walks along the format string one character at a time.
  * plain characters get printed as they are.
  * when it hits %, it hands the next letter to print_arg.
  * at the end it returns the total count.
  *
  * Example: _printf("Hi %s!\n", "Chloe");
  * prints: Hi Chloe! + newline, returns 10
  */

int _printf(const char *format, ...)
{
	va_list args; /* va_list = variable argument list: pile of extras behind ... */
	int i;
	int count;

	if (format == NULL) /* no format string at all is an error */
		return (-1);

	i = 0; /* position in format string */
	count = 0; /* characters printed (return value) */

	/* va_start = variable argument start: opens the pile of extras */
	/* it needs the last named parameter (format) to find the extras */
	va_start(args, format);

	while (format[i] != '\0')
	{
		if (format[i] != '%') /* plain character: print it as it is */
			count += _putchar(format[i]); /* adds 1 to the count (_putchar returns 1) */

		else
		{
			i++; /* move past % to look at letter (format[i]) */

			/* catches a % at the very end, like _printf("Hi%") */
			/* there's no letter to look at, so it closes pile and returns -1 */
			if (format[i] == '\0')
			{
				va_end(args); /* every va_start needs a va_end, even here */
				return (-1);
			}

			/* passes letter and address of pile */
			/* &args is why print_arg can move the pile forward for _printf too */
			count += print_arg(format[i], &args);
		}

		i++; /* moves past letter (or past plain character) to next one */
	}

	va_end(args); /* closes the pile */
	return (count);
}
