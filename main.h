#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h> /* for va_list, va_start, va_arg, va_end */
#include <stddef.h> /* for size_t, NULL */
#include <unistd.h> /* for write function */

int _printf(const char *format, ...); /* Custom printf function */
int _putchar(char c); /* Custom putchar function */
int print_str(char *s); /* Function to print a string */
int print_arg(char letter, va_list *args); /* Function to print an argument based on the format specifier */
int print_int(int n); /* Function to print an integer */

#endif
