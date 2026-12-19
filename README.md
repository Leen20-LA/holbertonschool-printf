# _printf

A custom implementation of a subset of the C standard library function `printf`, written as part of the Holberton School curriculum.

`_printf` writes formatted output to standard output and returns the number of characters printed, or `-1` on error.

## Requirements

| Requirement | Details |
|---|---|
| Allowed functions | `write`, `malloc`, `free`, `va_start`, `va_arg`, `va_end` |
| Standard | GNU C89 (`-std=gnu89`) |
| Compiler flags | `-Wall -Werror -Wextra -pedantic -std=gnu89` |
| Style | Betty style and documentation |

## Prototype

```c
int _printf(const char *format, ...);
```

## Supported Format Specifiers

| Specifier | Argument type | Behavior |
|---|---|---|
| `%c` | `int` (promoted `char`) | Prints a single character. A `'\0'` argument writes a null byte and counts as one character. |
| `%s` | `char *` | Prints a string. A `NULL` pointer prints `(null)`. |
| `%d` | `int` | Prints a signed decimal integer, including `INT_MIN`. |
| `%i` | `int` | Same as `%d`. |
| `%%` | none | Prints a literal `%`. |

## File Structure

| File | Description |
|---|---|
| `main.h` | Header file with include guard and function prototypes |
| `_putchar.c` | `_putchar`: writes one character to stdout using `write` |
| `_printf.c` | `_printf`: format parser; `print_int`: integer printing helper |
| `POST.md` | Reflective technical blog post on an AI-assisted code review |
| `ANALYSIS.md` | Structured technical analysis and AI review record |
| `README.md` | This file |

## Compilation

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o printf
```

Add your own file containing `main` to the directory before compiling.

## Usage Example

```c
#include "main.h"

/**
 * main - demonstrates _printf
 *
 * Return: Always 0
 */
int main(void)
{
	int len;

	len = _printf("Hello, %s!\n", "Holberton");
	_printf("Length: %d\n", len);
	_printf("Char: %c\n", 'A');
	_printf("Negative: %i\n", -762534);
	_printf("Minimum int: %d\n", -2147483647 - 1);
	_printf("Percent: %%\n");
	_printf("NULL string: %s\n", NULL);
	return (0);
}
```

Expected output, based on the code's logic:

```
Hello, Holberton!
Length: 18
Char: A
Negative: -762534
Minimum int: -2147483648
Percent: %
NULL string: (null)
```

## Edge-Case Behavior

| Input | Behavior |
|---|---|
| `_printf(NULL)` | Returns `-1` without printing. |
| `%s` with `NULL` | Prints `(null)`. |
| `INT_MIN` with `%d` / `%i` | Prints `-2147483648` correctly using unsigned negation. |
| Trailing `%` (e.g. `"abc%"`) | Prints the preceding text, then returns `-1`. |
| Unknown specifier (e.g. `%r`) | Prints `%r` literally and continues. |

## Limitations

The following are **not** supported:

- Field width (e.g. `%5d`)
- Precision (e.g. `%.3s`)
- Flags (`+`, space, `#`, `0`, `-`)
- Length modifiers (`l`, `h`)
- Other conversion specifiers (`%u`, `%o`, `%x`, `%X`, `%p`, `%b`, and others)
- Output buffering (each character is written with its own `write` call)

**Warning:** Because width and flags are not parsed, a format such as `"%5d %s"` treats `%5` as an unknown specifier without consuming its argument. Every later argument is then read with the wrong type, which is undefined behavior. Only use the supported specifiers listed above.

## Known Issues

- If `write` fails, its `-1` return value is added to the character count instead of causing `_printf` to return `-1`.
- `_printf` may exceed Betty's 40-line function limit. This has not been verified with Betty.

See [`ANALYSIS.md`](ANALYSIS.md) for the full review record.

## Authors

- Team 1: [Leen20-LA](https://github.com/Leen20-LA)
- Team 2: [Hassan-cyberlab](https://github.com/Hassan-cyberlab) 