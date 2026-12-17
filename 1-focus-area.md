# 1. Focus Area Selection

## Selected focus area

**Error Handling & Edge Cases**: NULL handling, invalid specifiers, boundary conditions, undefined behavior.

## Why this area

printf is the function that is called the most and trusted the most in a C program. It takes an untyped argument list, so the compiler cannot check that each argument matches its conversion when the format is not a string literal (and we compile with `-Wno-format`, which turns that check off completely). When the function gets bad input, nothing stops the program. It either prints the wrong thing, returns a wrong count, or reads memory it does not own. That is why the edge cases are where a printf implementation succeeds or fails.

In our implementation, error handling is concentrated in a few places, which makes it a good target for deep analysis:

| Location | Edge case handled (or not) |
|----------|----------------------------|
| `_printf.c` line 39 | `format == NULL` → `-1` |
| `_printf.c` line 49 | lone `%` at the end of the format → `-1` (after earlier output has already been written) |
| `_printf.c` lines 23–25 | unknown specifier → prints `%` + char, consumes **no** argument |
| `print_string.c` line 13 | `NULL` string → `(null)` |
| `print_number.c` line 18 | `INT_MIN` → computed as `-(n + 1) + 1` in unsigned to avoid signed overflow |
| `_putchar.c` | `write` failure → `-1`, which callers **add** to the count |
| `print_spec` `%c` | `'\0'` character → one NUL byte written, counted as 1 |

This area also needs reasoning that AI reviewers often get wrong: what the ISO C standard leaves undefined, what glibc actually does, and what the Holberton checker expects. These three answers are not always the same.

## Team note

The printf project was developed in a team (Milaf Alotaibi and Mohammed Jumah Alanazi). Each member must select a different focus area. My focus area is **Error Handling & Edge Cases**. My teammate must choose one of the other four areas (for example, Variadic Argument Handling or Output Buffering).

## Scope

- **Deep analysis**: all error paths and edge cases listed above, verified with test programs, `valgrind`, `-fsanitize=address,undefined` and `strace`.
- **Higher-level discussion**: parsing, variadic handling, memory (none is allocated), output buffering, style.
