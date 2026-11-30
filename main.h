#include <limits.h>
#include <stdio.h>
#include "main.h"

int main(void)
{
	int len;
	int len2;

	len = _printf("Let's try to printf a simple sentence.\n");
	len2 = printf("Let's try to printf a simple sentence.\n");
	printf("Length:[%d, %i]\n", len, len2);

	len = _printf("Negative:[%d]\n", -762534);
	len2 = printf("Negative:[%d]\n", -762534);
	printf("Length:[%d, %i]\n", len, len2);

	len = _printf("Positive:[%i]\n", 762534);
	len2 = printf("Positive:[%i]\n", 762534);
	printf("Length:[%d, %i]\n", len, len2);

	len = _printf("INT_MIN:[%d]\n", INT_MIN);
	len2 = printf("INT_MIN:[%d]\n", INT_MIN);
	printf("Length:[%d, %i]\n", len, len2);

	return (0);
}
