/* Shows how a write(2) failure changes the return value of _printf. */
#include <stdio.h>
#include <unistd.h>
#include "main.h"

int main(void)
{
	int a, b, c;

	close(1); /* every write(1, ...) now fails with EBADF */
	a = _printf("hello\n");
	b = _printf("%s\n", "a long string that is printed through print_string");
	c = _printf("x%s", "abcdefghij");
	fprintf(stderr, "literal only : %d (expected -1)\n", a);
	fprintf(stderr, "mostly %%s   : %d (expected -1)\n", b);
	fprintf(stderr, "mixed        : %d (expected -1)\n", c);
	return (0);
}
