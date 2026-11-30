#include "main.h"

/**
 * print_int - prints an integer and returns the count of characters
 * @n: the integer to print
 *
 * Return: number of characters printed
 */
int print_int(int n)
{
	int count = 0;
	unsigned int num = n;
	char buffer[20];
	int i = 0;

	if (n < 0)
	{
		count += _putchar('-');
		num = -num;
	}

	if (num == 0)
		buffer[i++] = '0';

	while (num > 0)
	{
		buffer[i++] = (num % 10) + '0';
		num /= 10;
	}

	while (i > 0)
	{
		count += _putchar(buffer[--i]);
	}

	return (count);
}

/**
 * _printf - produces output according to a format
 * @format: character string with format specifiers
 *
 * Return: number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i = 0, count = 0;

	if (format == NULL)
		return (-1);

	va_start(args, format);

	while (format[i] != '\0')
	{
		if (format[i] == '%')
		{
			i++;
			if (format[i] == '\0')
			{
				va_end(args);
				return (-1);
			}

			if (format[i] == 'c')
				count += _putchar(va_arg(args, int));
			else if (format[i] == 's')
			{
				char *str = va_arg(args, char *);

				if (str == NULL)
					str = "(null)";
				while (*str)
				{
					count += _putchar(*str);
					str++;
				}
			}
			else if (format[i] == 'd' || format[i] == 'i')
			{
				count += print_int(va_arg(args, int));
			}
			else if (format[i] == '%')
				count += _putchar('%');
			else
			{
				count += _putchar('%');
				count += _putchar(format[i]);
			}
		}
		else
			count += _putchar(format[i]);
		i++;
	}
	va_end(args);
	return (count);
}
