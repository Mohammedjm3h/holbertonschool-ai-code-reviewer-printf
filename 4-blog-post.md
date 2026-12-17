# Can an AI Review Low-Level C? I Tested It on My Own printf

*By Mohammed Jumah Alanazi, Holberton School Saudi Arabia*

## Introduction

At Holberton School, my teammate Milaf Alotaibi and I built `_printf`, our own version of the C `printf` function. It is about 140 lines of C89 code across five files. It handles `%c`, `%s`, `%%`, `%d` and `%i`, and writes directly to standard output with the `write` system call. It uses no buffer and allocates no memory.

For this project, I gave the complete codebase to an AI model (Claude, by Anthropic) and asked it to act as a code reviewer. I did not want fixes. I wanted to see how well an AI reasons about the parts of C that usually cause problems: variadic arguments, integer limits, system call failures, and undefined behaviour. Then I checked every claim against the C standard, the man pages, and real test runs on gcc 13.3 / glibc 2.39.

## Focus Area

The project asks each student to choose one area for deep analysis. I chose **Error Handling & Edge Cases**: `NULL` inputs, invalid or incomplete specifiers, `INT_MIN`, NUL characters and write failures.

I chose it because printf receives an untyped argument list. When the format is wrong, nothing at compile time or run time protects the program. In our code, error handling is concentrated in a few lines: the `NULL` format check, the trailing `%` check, the unknown-specifier branch, the `(null)` substitution, the `INT_MIN` conversion, and the return value of `write`. Each one is a place where "what the C standard says", "what glibc does" and "what the Holberton checker expects" can be different answers.

## AI Prompt

This is the exact prompt I used. The five source files and the test file followed it.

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

## Summary of AI Feedback

The AI produced a structured review with about 20 observations. The main points were:

- **Error propagation**: `_putchar` returns −1 on failure, and the callers add that −1 to the character count, so `_printf` returns a wrong number instead of −1. `print_string` ignores write failures completely.
- **va_list misalignment**: unsupported flags such as `"% d"` are treated as unknown specifiers. The argument is not consumed, so every later conversion reads the wrong argument.
- **Correct low-level choices**: passing `va_list *` to the dispatcher, the safe one-character look-ahead, and `INT_MIN` handling without signed overflow.
- **Performance**: one `write` system call per character, with a recommendation to add an output buffer.
- **Edge cases**: `(null)` for `NULL` strings, NUL characters and `NULL` format were all reported as correct. Partial output before returning −1 for `"abc%"` was described as consistent with glibc.
- **Style**: dispatch table instead of an `if` chain, header hygiene, `STDOUT_FILENO` instead of `1`.

## Critical Evaluation

I classified each item as correct and useful, superficial, incorrect, or unsafe. The result: 10 correct and useful, 7 superficial or incomplete, 2 incorrect, 1 technically invalid, and 3 important issues missed.

**Where the AI was right, and the reality was worse.** I closed stdout and called `_printf`. The return values were −6, 49 and 9, never −1. When `%s` output dominates, the result is a *positive* number, so a caller that checks `< 0` never sees the error. The AI found a real bug in our code.

**The va_list finding was the deepest insight.** `_printf("[%d][% d][%d]\n", 1, 2, 3)` printed `[1][% d][2]`. The third conversion printed the second argument. With a pointer conversion later in the format, this shift would make `va_arg` read an integer as a `char *`. That is a memory-safety issue that only looks like a formatting difference. I did disagree with the "major" severity, though. Flags were out of scope for our mandatory tasks, and consuming *no* argument for an unknown type is the only safe choice.

**Where the AI was wrong: the trailing `%`.** The AI said returning −1 "matches the standard printf", and that writing `abc` before returning −1 "is also what glibc does". Both claims fail:

- ISO C says an invalid conversion specification is undefined behaviour. There is no standard result to match. The −1 is a Holberton requirement.
- On glibc 2.39, `printf("abc%")` returns −1 and writes **nothing**. glibc formats into a buffer, so the failed call does not reach the output. Our unbuffered `_printf` writes `abc` first and cannot take it back.

The AI assumed two implementations behave the same and did not consider how buffering changes the observable result of an error. It also contradicted itself: at the end of the review it said it was "not fully certain" because the behaviour is undefined, after it had stated the opposite as fact.

**Where the advice was unsafe: "handle partial writes and retry".** `_putchar` always writes exactly one byte. A partial write of one byte is impossible. A blind retry loop on −1 would turn `EBADF` or `EPIPE` into an infinite loop. Only `EINTR` is retryable. This is generic network-programming advice applied to the wrong context. Ironically, partial writes *would* matter if we applied the AI's own buffering suggestion, but it did not connect the two.

**What the AI missed.** Our `tests/main.c` mixes unbuffered `_printf` with buffered `printf`. When stdout is a pipe, all the `printf` lines appear after all the `_printf` lines, so a side-by-side comparison is misleading. The README also compiles with `-Wno-format`, which disables the compiler warning that would catch most argument mismatches. The AI saw both files and flagged neither.

## Reflection on AI as a Reviewer

**Strengths.** The AI was fast, structured and good at local reasoning. If the answer can be read from the code itself (is this `va_end` on every path, can this subtraction overflow, is this index in bounds), it was almost always right. It also found the write-error bug, which our team and our tests had missed.

**Limitations.** It was weak wherever the answer depends on something outside the code: what the C standard leaves undefined, what a specific libc version actually does, how buffering interacts with other output, and what the project constraints make in or out of scope. Its tone was the same for verified facts and for guesses, and one hedge at the end does not undo a confident wrong claim in the middle.

**Risks in low-level C.** In systems code, a plausible but wrong recommendation is worse than no recommendation. "Retry on failure" sounds responsible and creates an infinite loop. "Matches the standard" sounds authoritative and hides undefined behaviour. A student who applies AI feedback without testing can make code less safe while believing it is more robust.

## Conclusion

I would trust an AI reviewer as a **first pass**: a fast, tireless checklist that points at lines worth a second look. It found one real bug that we had missed. I would not trust it as the final word on systems code. Every claim about undefined behaviour, library behaviour or system calls must be verified with the standard, the man pages and a test run. In this review, the two claims I did not verify first were the two that were wrong.

AI is a useful reviewer for C code only when a human treats it as a fallible colleague, not as an authority.

---

*Full report, prompt, raw AI output and test programs:* `https://github.com/Mohammedjm3h/holbertonschool-ai-code-reviewer-printf`
