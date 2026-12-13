#ifndef MAIN_H
#define MAIN_H

#include <unistd.h>
#include <stdarg.h>

/*Prototypes*/
int _printf(const char *format, ...);
int (*handle_conversion(char specifier))(va_list *args);
int print_char(va_list *args);
int print_str(va_list *args);
int print_int(va_list *args);

#endif
