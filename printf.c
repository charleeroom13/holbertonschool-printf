#include "main.h"
#include <stdarg.h>

/**
 * print_str - prints %s
 * @args: pointer to the users arguments
 *
 * Return: amount of bytes written
 */
int print_str(va_list *args)
{
	char *str;
	int count;

	count = 0;

	str = va_arg(*args, char *);

	if (str == NULL)
	{
		str = "(null)";
	}

	while (*str != '\0')
	{
		if (write(1, str, 1) != 1)
		{
			return (-1);
		}
		count++;
		str++;
	}

	return (count);
}

/**
 * print_char - prints characters with the %c
 * @args: pointer to user's arguments
 *
 * Return: amount of bytes written
 */
int print_char(va_list *args)
{
	char c;

	c = va_arg(*args, int);

	return (write(1, &c, 1));
}

/**
 * handle_conversion - returns a function based on the specifier
 * @specifier: the type of character
 *
 * Return: pointer to the corresponding function, or NULL
 */
int (*handle_conversion(char specifier))(va_list *args)
{
	if (specifier == 'c')
	{
		return (print_char);
	}
	else if (specifier == 's')
	{
		return (print_str);
	}
	else if (specifier == 'd' || specifier == 'i')
	{
		return (print_int);
	}
	return (NULL);
}

/**
 * process_conversion - processes conversion when you encounter %
 * @format: pointer to the current position in the format string
 * @args: address of the original argument
 *
 * Return: Returns number of bytes written, or -1 on error
 */
int process_conversion(const char *format, va_list *args)
{
	int (*print)(va_list *args);

	if (*(format + 1) == '\0')
	{
		return (-1);
	}

	print = handle_conversion(*(format + 1));

	if (print != NULL)
	{
		return (print(args));
	}
	else if (*(format + 1) == '%')
	{
		return (write(1, format, 1));
	}
	else
	{
		if (write(1, format, 2) != 2)
		{
			return (-1);
		}

		return (2);
	}
}

/**
 * _printf - Produces the output according to the format
 * @format: Pointer to the format string
 *
 * Return: The number of characters printed
 */
int _printf(const char *format, ...)
{
	va_list args;
	int tot_count; /* Total count to return */
	int count; /* Count for specific specifier */

	tot_count = 0;

	if (format == NULL)
	{
		return (-1);
	}

	va_start(args, format);

	while (*format != '\0')
	{
		if (*format == '%')
		{
			count = process_conversion(format, &args);
			format++;
		}
		else
		{
			count = write(1, format, 1);
		}

		if (count == -1)
		{
			va_end(args);
			return (-1);
		}

		tot_count += count;
		format++;
	}

	va_end(args);
	return (tot_count);
}


