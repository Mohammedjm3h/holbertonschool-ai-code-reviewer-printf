# AI-Assisted Code Reviewer (printf)

Individual analysis for the Holberton School project **AI-Assisted Code Reviewer (printf)**.

- **Student**: Mohammed Jumah Alanazi ([Mohammedjm3h](https://github.com/Mohammedjm3h))
- **Codebase analyzed**: our team's printf, [Milafabdullah/holbertonschool-printf](https://github.com/Milafabdullah/holbertonschool-printf) (commit `1146e71`), written with Milaf Alotaibi
- **Focus area**: **Error Handling & Edge Cases**
- **AI tool**: Claude (Anthropic)

The printf code was **not modified**. All experiments use separate test programs.

## Contents

| Task | File |
|------|------|
| 0. Codebase Confirmation and Global Understanding | [`0-codebase-understanding.md`](0-codebase-understanding.md) |
| 1. Focus Area Selection | [`1-focus-area.md`](1-focus-area.md) |
| 2. AI-Assisted Code Review: exact prompt | [`2-ai-prompt.md`](2-ai-prompt.md) |
| 2. AI-Assisted Code Review: full AI response | [`2-ai-review.md`](2-ai-review.md) |
| 3. Analysis and Critique of AI Feedback | [`3-critique.md`](3-critique.md) |
| 4. Reflective Technical Blog Post | [`4-blog-post.md`](4-blog-post.md) |
| Evidence (test programs and raw output) | [`evidence/`](evidence/) |

## Reproducing the evidence

```bash
git clone https://github.com/Milafabdullah/holbertonschool-printf.git
cd evidence
gcc -Wall -Wextra -Wno-format -I../holbertonschool-printf ../holbertonschool-printf/*.c edge_cases.c -o edge_cases
./edge_cases | cat -A
gcc -I../holbertonschool-printf ../holbertonschool-printf/*.c write_error.c -o write_error && ./write_error
gcc -I../holbertonschool-printf ../holbertonschool-printf/*.c syscalls.c -o syscalls && strace -c -e trace=write ./syscalls > /dev/null
```

Environment used: gcc 13.3.0, glibc 2.39, Ubuntu 24.04. The single AddressSanitizer warning in `evidence/output.txt` is about glibc's own `printf("%K")` in the test file, not about `_printf`.

## Key findings (short)

1. **Correct, real bug**: write failures are added into the count. With stdout closed, `_printf` returns −6, 49 or 9 instead of −1.
2. **Correct, deep**: unsupported flags (`"% d"`) leave the argument in the `va_list`, so later conversions are shifted.
3. **Incorrect**: the AI claimed that returning −1 for a trailing `%` "matches the standard" (it is undefined behaviour) and that glibc also writes partial output (glibc 2.39 writes nothing).
4. **Unsafe**: "retry partial writes" does not apply to a 1-byte `write`, and blind retry on errors such as `EBADF` loops forever.
5. **Missed**: the test file mixes buffered and unbuffered output, and `-Wno-format` disables compile-time argument checking.
