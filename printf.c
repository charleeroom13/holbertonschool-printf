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

	str = va_arg(*args, char*);

	if (str == NULL)
	{
		str = "(null)";
	}

	while (*str != '\0')
	{
		if (write(1, str, 1) == -1)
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
 * @specfier: the type of character
 *
 * Return: a pointer to the address of the function pointer else NULL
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
	int (*print)(va_list *args);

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
			if (*(format + 1) == '\0')
			{
				va_end(args);
				return (-1);
			}

			print = handle_conversion(*(format+1));

			if (print != NULL)
			{
				count = print(&args);
			}
			else if (*(format + 1) == '%')
			{
				count = write(1, format, 1);
			}
			else
			{
				count = write(1, format, 2);
				if (count != 2)
					count = -1;
			}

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

		tot_count = tot_count + count;
		format++;
	}

	va_end(args);
	return (tot_count);
}

