# 0. Codebase Confirmation and Global Understanding

## Codebase analyzed

I am analyzing **my own team's printf implementation** (not the provided base implementation):

- Repository: [Milafabdullah/holbertonschool-printf](https://github.com/Milafabdullah/holbertonschool-printf)
- Authors: Milaf Alotaibi and Mohammed Jumah Alanazi
- Commit analyzed: `1146e71` ("Remove compiled test binary")
- The code was **not modified** for this analysis. All experiments were done with separate test programs (see [`evidence/`](evidence/)).

## Files reviewed

| File | Lines | Responsibility |
|------|------:|----------------|
| `main.h` | 13 | Include guard, `<stdarg.h>` / `<unistd.h>`, prototypes for all functions |
| `_printf.c` | 61 | `_printf` (format scanner, `va_list` owner) and `print_spec` (specifier dispatcher) |
| `_putchar.c` | 13 | Writes one byte to fd 1 with `write(2)` |
| `print_string.c` | 22 | Prints a C string, substitutes `(null)` for `NULL` |
| `print_number.c` | 32 | Prints a signed `int` in base 10, handles `INT_MIN` |
| `tests/main.c` | 38 | Manual test comparing `_printf` against `printf` (outside the library build) |

## Overall architecture

```
_printf(format, ...)
 ├─ va_start / va_end  (owns the va_list)
 ├─ scans format char by char
 │   ├─ ordinary char ──────────────► _putchar ─► write(1, &c, 1)
 │   └─ '%' + next char ──► print_spec(c, &args)
 │                            ├─ 'c' ─► _putchar(va_arg(*args, int))
 │                            ├─ 's' ─► print_string(va_arg(*args, char *))
 │                            ├─ '%' ─► _putchar('%')
 │                            ├─ 'd','i' ─► print_number(va_arg(*args, int))
 │                            └─ other ─► prints "%" + c (no argument consumed)
 └─ returns the accumulated count, or -1
```

It is a **single-pass, unbuffered, stateless** design:

- **Parsing**: one character of look-ahead (`format[i + 1]`). There is no notion of flags, width, precision or length modifiers; a conversion is always exactly two characters (`%` + one letter).
- **Dispatch**: an `if` chain in `print_spec`, not a function-pointer table.
- **Variadic handling**: `_printf` owns the `va_list`; it passes a **pointer** (`va_list *`) to `print_spec`, so every `va_arg` advances the caller's list. This is the portable way to share a `va_list` across functions.
- **Output**: every character is a separate `write(1, &c, 1)` system call. No buffer, no `malloc`, no heap memory at all.
- **Counting**: each helper returns the number of characters it printed, and `_printf` sums them.

## Known constraints inherited from the original project

- Allowed functions: `write`, `malloc`, `free`, `va_start`, `va_end`, `va_copy`, `va_arg` (no standard `printf` family inside the library).
- Compiled with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89` (C89 style: declarations at the top of blocks).
- Betty style: max 5 functions per file, max 40 lines per function, documented functions.
- Mandatory specifiers only: `c`, `s`, `%` (task 0) and `d`, `i` (task 1). Flags, width, precision, length modifiers and other conversions (`b`, `u`, `o`, `x`, `X`, `S`, `p`, `r`, `R`) were not implemented.
- `_printf` must return the number of characters printed (excluding the null byte), or `-1` on error.
- Holberton's checker expects `-1` for `format == NULL` and for a format ending in a lone `%`.
