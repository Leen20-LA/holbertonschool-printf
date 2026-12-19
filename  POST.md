# Reviewing My `_printf` with an AI: What It Caught, What It Missed

## 1. Introduction

The Holberton `_printf` project asks students to rebuild a subset of the C standard library's `printf` under tight constraints. The only allowed functions are `write`, `malloc`, `free`, and the `va_*` macros. The code must compile cleanly with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89` and pass the Betty style checker.

My implementation has three files. `main.h` holds the prototypes. `_putchar.c` is a one-line wrapper around `write(1, &c, 1)`. `_printf.c` contains the format-parsing loop and an integer helper, `print_int`. The mandatory specifiers are `%c`, `%s`, `%d`, `%i`, and `%%`.

This post covers a single AI-assisted code review of that repository. It looks at what the review found and how reliable its conclusions were. No tests were run as part of this exercise. Every claim below comes from static reading of the code.

## 2. Focus Area: Error Handling & Edge Cases

I chose error handling and edge cases because they are where a `printf` reimplementation actually breaks. The happy path is easy: walk the string, switch on the character after `%`, print. The hard questions sit at the boundaries:

- What happens when `format` is NULL?
- What happens with a trailing `%`?
- What happens with a NULL string argument?
- What happens with `INT_MIN`?
- What happens when `write` fails?
- What happens when the format contains something the implementation doesn't support?

These cases matter for a second reason. The edge cases of variadic functions are where undefined behavior hides. In C, undefined behavior often produces output that looks correct right up until it doesn't.

## 3. AI Prompt

The prompt I sent, verbatim:

> https://github.com/Leen20-LA/holbertonschool-printf
>
> Act as a senior C code reviewer. Review this Holberton `_printf` implementation.
>
> Constraints: only `write`, `malloc`, `free`, and `va_*` allowed; compiled with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89`; Betty style; specifiers `%c %s %d %i %%` only. Do not rewrite or optimize the code, and do not give corrected code.
>
> Review:
> 1. Structure and readability
> 2. Logical correctness
> 3. Memory safety
> 4. Error handling and edge cases / undefined behavior
> 5. Efficiency
>
> For each issue: cite the function, rate severity and your confidence, and separate real bugs from style opinions.
>
> CODE FILES (main.h, _putchar.c, _printf.c):

The prompt names `main.h`, `_putchar.c`, and `_printf.c` as the files under review. The source itself was not pasted into the message. The AI retrieved all three files from the linked repository. Its fetch tool stripped whitespace from the files, and the AI disclosed this. As a result, indentation and trailing-whitespace checks were outside what it could assess.

## 4. Summary of AI Feedback

The review concluded that the core logic is correct for all five mandatory specifiers. It found no memory-safety issues.

It raised two real problems. The first is a likely Betty failure. By its count, `_printf` has about 49 non-blank lines, which exceeds Betty's 40-line limit per function. The AI rated its confidence at roughly 85%. The second is an error-propagation bug. Every call site uses `count += _putchar(...)`. If `write` fails, the -1 it returns gets added to the running count, and output continues after the failure.

The review also listed several behaviors as correct even though they might look suspicious. It covered the `INT_MIN` handling, the buffer size, `va_start`/`va_end` pairing, and the trailing-`%` return value. It also covered NULL strings printing `(null)` and `%c` with a null byte.

Its style notes were that `print_int` has no prototype in the header and is not `static`. It also noted that the if/else dispatch chain scales poorly compared with a specifier-to-function table. On the repository level, it pointed out the near-empty README and the likely missing man page and AUTHORS file. On efficiency, it noted one syscall per character, which only matters for the advanced buffering task.

## 5. Critical Evaluation

### Valid bugs

**The write-error propagation bug is real.** The diagnosis is precise. `count += _putchar(...)` turns a failed write into a decremented count rather than a -1 return. The AI also rated the severity sensibly as low to medium, since this only triggers when stdout is closed or broken.

**The Betty length finding is probably right, but it is an inference.** The AI counted lines from a whitespace-stripped view. It did not run Betty. The confidence rating was honest, but this finding stays unverified until Betty actually runs.

### Nuanced and out-of-scope issues

This is where the review fell short. It said unknown specifiers like `%r` print literally, matching the checker's expectations. That is true for `%r` on its own, which matches glibc's visible output.

The more dangerous case is unsupported width or flags. Take `_printf("%5d %s", 42, "hi")`. The parser sees `%5`, treats `5` as an unknown specifier, and prints `%5`. Then it prints the following `d` as a literal character. No `va_arg` is consumed for the `42`.

When the parser reaches `%s`, it calls `va_arg(args, char *)` and receives the integer `42` instead. Dereferencing that is undefined behavior and very likely a crash. A single unsupported modifier misaligns every argument after it.

The specifier set in my prompt makes width and flags formally out of scope. Even so, a senior reviewer would flag this misalignment risk, because it turns "unsupported" into "memory-unsafe." The AI did not raise it.

### Style opinions

The missing `print_int` prototype and the inline dispatch chain are fair observations, and the AI correctly labeled them as opinions. The dispatch-table suggestion has a practical upside: it would likely fix the Betty length issue too.

### Correct behaviors

The AI was right to defend several pieces of code that a less careful reviewer might wrongly flag:

- **`INT_MIN`.** `unsigned int num = n;` followed by `num = -num;` is well-defined, because unsigned negation wraps modulo 2^32. This yields `2147483648`, so `-2147483648` prints correctly.
- **`%c` with `va_arg(args, int)`.** This is the correct way to read a `char` argument, because variadic arguments undergo default promotion to `int`. Reading it as `char` would be undefined behavior.
- **NULL handling.** `format == NULL` returns -1 before `va_start` is ever called. A NULL `%s` argument prints `(null)`, which matches glibc's behavior and Holberton's expectations.
- **`va_list` cleanup.** `va_end` is called on every exit path after `va_start`, including the early return for a trailing `%`.

Recognizing correct code is part of a review's value. False positives cost a student time and can push them to "fix" working code into broken code.

## 6. Reflection on AI as a Reviewer

**Strengths.** The AI was systematic. It covered every category I asked for, cited specific functions, and kept bugs separate from opinions. It handled C semantics that trip up humans, such as unsigned wraparound, default argument promotion, and `va_end` pairing, and got them right. It was also transparent about the limits of its input, disclosing the stripped whitespace instead of guessing at indentation.

**Limitations.** Its analysis followed the inputs it was given. It checked the five specifiers I listed and missed the interaction between unsupported input and the variadic argument stream. That bug lives outside the spec, which is exactly where real defects tend to be. Its Betty finding was also an estimate from line counting, not a tool result.

**Risks.** The biggest risk is confident completeness. A structured review with confidence ratings reads as exhaustive, and that can discourage the reader from probing further. The confidence ratings themselves are self-reported. They are useful signals, not calibrated probabilities. In low-level C, the gap between "looks correct" and "is correct" often hides in undefined behavior, which no amount of reading can rule out the way testing and sanitizers can.

## 7. Conclusion

AI can be trusted as a first-pass reviewer for systems code. It is good at explaining language semantics, catching common error-handling gaps, and confirming that tricky-looking code is actually correct. It should not be trusted as the final word.

Its findings should be treated as hypotheses to verify. Betty should confirm the style issues, and compiler warnings, test cases, and tools like Valgrind or `-fsanitize=address,undefined` should confirm the runtime behavior. Its silence should never be read as safety. The most valuable thing the AI found here was a real bug, and the most valuable thing it missed was undefined behavior just outside the stated scope. That is a useful summary of where AI review stands for low-level C: a sharp assistant, but not yet a substitute for adversarial testing and human judgment.

#C #Holberton #printf #CodeReview #AI #SystemsProgramming #UndefinedBehavior #SoftwareEngineering