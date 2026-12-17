/* Edge-case tests for the focus area. The library code is NOT modified. */
#include <stdio.h>
#include <limits.h>
#include "main.h"

int main(void)
{
	int a, b;

	a = _printf("[%d|%i]\n", INT_MIN, INT_MAX); fflush(stdout);
	b = printf("[%d|%i]\n", INT_MIN, INT_MAX); fflush(stdout);
	printf("1) INT_MIN/INT_MAX     _printf=%d printf=%d\n", a, b); fflush(stdout);

	a = _printf("abc%"); fflush(stdout);
	printf("  <- 2) trailing %% _printf=%d\n", a); fflush(stdout);
	b = printf("abc%"); fflush(stdout);
	printf("  <- 2) trailing %% printf=%d\n", b); fflush(stdout);

	a = _printf("[%d][% d][%d]\n", 1, 2, 3); fflush(stdout);
	b = printf("[%d][% d][%d]\n", 1, 2, 3); fflush(stdout);
	printf("3) va_list misalignment _printf=%d printf=%d\n", a, b); fflush(stdout);

	a = _printf("[%K][%!]\n"); fflush(stdout);
	b = printf("[%K][%!]\n"); fflush(stdout);
	printf("4) unknown specifiers  _printf=%d printf=%d\n", a, b); fflush(stdout);

	a = _printf("[%s]\n", (char *)0); fflush(stdout);
	b = printf("[%s]\n", (char *)0); fflush(stdout);
	printf("5) NULL string         _printf=%d printf=%d\n", a, b); fflush(stdout);

	a = _printf("%c", '\0'); fflush(stdout);
	b = printf("%c", '\0'); fflush(stdout);
	printf("\n6) NUL char           _printf=%d printf=%d\n", a, b); fflush(stdout);

	a = _printf(NULL);
	printf("7) NULL format         _printf=%d\n", a);
	return (0);
}
