*This project has been created as part of the 42 curriculum by <login>.*

# ft_printf

## Description

`ft_printf` is a reimplementation of the C standard library function `printf()`. The goal of the project is to learn how variadic functions work in C (`va_start`, `va_arg`, `va_end`) and to build a small, reusable library, `libftprintf.a`, that can be added to `libft` and used in later projects.

The prototype is:

```c
int	ft_printf(const char *format, ...);
```

It writes the formatted output to the standard output and returns the number of characters printed, or `-1` if an error occurs.

### Supported conversions

| Conversion | Output |
|------------|--------|
| `%c` | A single character |
| `%s` | A string (`(null)` if the pointer is NULL) |
| `%p` | A `void *` pointer in hexadecimal, prefixed with `0x` (`(nil)` if NULL) |
| `%d` | A signed decimal integer |
| `%i` | A signed decimal integer |
| `%u` | An unsigned decimal integer |
| `%x` | An unsigned integer in lowercase hexadecimal |
| `%X` | An unsigned integer in uppercase hexadecimal |
| `%%` | A literal percent sign |

The bonus part (flags `-0.# +` and field width) is not implemented.

## Instructions

### Compilation

```bash
make
```

This compiles the sources with `cc -Wall -Wextra -Werror` and creates `libftprintf.a` at the root of the repository using `ar`.

Other rules:

```bash
make clean
```
Removes the object files.

```bash
make fclean
```
Removes the object files and `libftprintf.a`.

```bash
make re
```
Rebuilds everything from scratch.

### Usage

Include the header and link the library:

```c
#include "ft_printf.h"

int	main(void)
{
	ft_printf("Hello %s, you are %d years old\n", "world", 42);
	return (0);
}
```

```bash
cc main.c -L. -lftprintf -o test
```

## Algorithm and data structure

### Overall flow

`ft_printf` walks through the format string one character at a time:

1. If the character is not `%`, it is written directly with `write` and the counter is increased by one.
2. If the character is `%`, the next character is read as the conversion specifier and passed to a dispatcher (`ft_convert`) together with a pointer to the `va_list`.
3. The dispatcher pulls the next argument with `va_arg`, using the type that matches the specifier, and calls the right print function.
4. Each print function returns the number of characters it wrote, which is added to the total. If any `write` fails, `-1` is propagated up and `ft_printf` returns `-1`.

### Why this design

- **No buffer.** The subject forbids reproducing `printf`'s buffer management, so every character is written immediately with `write`. This keeps the code simple and makes it impossible to leak memory, since nothing is allocated with `malloc`.
- **A single dispatcher.** All conversions go through one function made of `if` checks. Adding a new conversion only means adding one line there and, if needed, one helper function.
- **One generic number printer.** `ft_putnbr_base` prints any unsigned number in any base by recursion: it first prints `n / base_length`, then the digit `n % base_length`. The base is just a string (`"0123456789"`, `"0123456789abcdef"`, `"0123456789ABCDEF"`), so `%u`, `%x`, `%X` and `%p` all reuse the same function. Recursion gives the digits in the correct order without needing a temporary array.
- **Wide integer types.** `ft_putnbr_base` takes an `unsigned long long` so it can print a full 64-bit pointer address. `ft_putnbr` converts the `int` to a `long long` before negating it, so `INT_MIN` is handled correctly without overflow.
- **Passing `va_list` by pointer.** The dispatcher receives `va_list *` so that every `va_arg` call advances the same argument list owned by `ft_printf`.

### Edge cases

- `%s` with a NULL pointer prints `(null)`.
- `%p` with a NULL pointer prints `(nil)`, matching the Linux `printf`.
- A lone `%` at the end of the format string makes `ft_printf` return `-1`.
- An unknown specifier such as `%k` is printed as is (`%k`).
- A NULL format string returns `-1`.

## Resources

- `man 3 printf`: format specifiers and return value of the original function.
- `man 3 stdarg`: documentation of `va_start`, `va_arg`, `va_copy` and `va_end`.
- [cppreference: Variadic functions](https://en.cppreference.com/w/c/variadic)
- [cppreference: printf](https://en.cppreference.com/w/c/io/fprintf)
- The 42 Norm, for coding style rules.

### AI usage

An AI assistant (Claude) was used to generate the source code (`ft_printf.c`, `ft_printf_utils.c`, `ft_printf.h`), the `Makefile`, a small test program comparing the output with the real `printf`, and this README. The code was then reviewed, tested and studied so that every part of it can be explained during evaluation.
