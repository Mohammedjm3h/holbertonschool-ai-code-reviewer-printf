# 2. AI-Assisted Code Review: Prompt

- **AI tool**: Claude (Anthropic), Opus model, chat interface
- **Date**: 17 December 2026
- **Input**: the exact prompt below, followed by the full content of all 5 source and header files (`main.h`, `_printf.c`, `_putchar.c`, `print_string.c`, `print_number.c`) and `tests/main.c`, each preceded by its file name.

## Exact prompt used (verbatim)

```text
You are acting as a senior C code reviewer. Below is the complete source code of a
custom printf implementation (_printf) written for the Holberton School printf
project. Constraints of the project: C89 (gcc -Wall -Werror -Wextra -pedantic
-std=gnu89), allowed functions are write, malloc, free, va_start, va_end, va_copy
and va_arg; required conversion specifiers are %c, %s, %%, %d and %i; _printf must
return the number of characters printed (excluding the null byte) or -1 on error.

Review the ENTIRE codebase and give me feedback on:
1. Code structure and readability
2. Logical correctness (does each specifier behave like the standard printf?)
3. Memory safety and low-level concerns (pointers, va_list usage, integer overflow,
   system calls)
4. Edge cases and undefined behavior (NULL inputs, invalid or incomplete specifiers,
   INT_MIN/INT_MAX, '\0' characters, write errors)
5. Efficiency and architectural decisions

Rules for your answer:
- Do NOT rewrite the code.
- Do NOT optimize the code.
- Do NOT provide fixed versions of the functions or patches.
- Only describe problems and observations, point to the file and line, explain why
  each one matters, and rate its severity (critical / major / minor / style).
- If you are not sure about a claim, say so.

The code follows.
```

The full AI response is saved verbatim in [`2-ai-review.md`](2-ai-review.md).
