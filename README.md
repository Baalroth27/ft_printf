*This project has been created as part of the 42 curriculum by ilbozhek.*

# ft_printf

## Description

`ft_printf` is a reimplementation of the standard C library function `printf()`.
The goal of the project is to recreate a variadic function able to format and
print data to the standard output, while learning how variadic functions work
in C (`<stdarg.h>`) and how to manage an arbitrary number of arguments of
different types.

The result is compiled into a static library, **`libftprintf.a`**, that can be
linked into any other C program. The function follows the prototype:

```c
int ft_printf(const char *format, ...);
```

It returns the number of characters printed, just like the original `printf`.

### Supported conversions

| Specifier | Description                                              |
|-----------|----------------------------------------------------------|
| `%c`      | A single character                                       |
| `%s`      | A string (`(null)` is printed for a `NULL` pointer)      |
| `%p`      | A pointer address in hexadecimal (`0x...`, `(nil)` if 0) |
| `%d`      | A signed decimal integer                                 |
| `%i`      | A signed decimal integer                                 |
| `%u`      | An unsigned decimal integer                              |
| `%x`      | An unsigned number in lowercase hexadecimal              |
| `%X`      | An unsigned number in uppercase hexadecimal              |
| `%%`      | A literal percent sign                                   |

> Note: This implementation covers the mandatory conversions. Flags, field
> width and precision (e.g. `%-5.2d`) are part of the bonus and are not handled.

## Instructions

### Requirements
- A C compiler (`cc` was used for this project)
- `make`
- `ar` (to build the static library archive)

### Compilation

Clone the repository and run `make` at its root:

```bash
git clone <repository-url> <folder-name>
cd <folder-name>
make
```

This produces the static library **`libftprintf.a`**.

Available Makefile rules:

| Rule      | Effect                                            |
|-----------|---------------------------------------------------|
| `make`    | Build `libftprintf.a` (default target `all`)      |
| `clean`   | Remove the object files (`.o`)                    |
| `fclean`  | Remove the object files and the library           |
| `re`      | Run `fclean` then rebuild everything              |

The library is compiled with the flags `-Wall -Werror -Wextra`.

### Usage

1. Include the header in your source file:

   ```c
   #include "ft_printf.h"
   ```

2. Compile your program and link it against the library:

   ```bash
   cc main.c -L. -lftprintf -o my_program
   ```

#### Example

```c
#include "ft_printf.h"

int main(void)
{
    int count;

    count = ft_printf("Hello, %s! You are number %d.\n", "world", 42);
    ft_printf("Hex: %x | Pointer: %p | Char: %c\n", 255, &count, 'A');
    ft_printf("%d characters were printed on the first line.\n", count);
    return (0);
}
```

Possible output:

```
Hello, world! You are number 42.
Hex: ff | Pointer: 0x7ffced3c4b3c | Char: A
33 characters were printed on the first line.
```

## Project structure

| File            | Responsibility                                                        |
|-----------------|-----------------------------------------------------------------------|
| `ft_printf.c`   | Entry point: parses the format string and dispatches each conversion  |
| `ft_printstr.c` | `ft_putchar` and `ft_putstr` — character and string output            |
| `ft_printnbr.c` | `ft_putnbr` (signed) and `ft_putunbr` (unsigned) integer output       |
| `ft_printhex.c` | `ft_printhex` — lowercase / uppercase hexadecimal output              |
| `ft_printptr.c` | `ft_printptr` — pointer addresses in hexadecimal                      |
| `ft_printf.h`   | Header with the prototypes and required includes                      |
| `Makefile`      | Build rules for the static library                                    |

## Algorithm and technical choices

### Parsing and dispatching

`ft_printf` walks the format string character by character with a single loop.
For any normal character it is written directly to the standard output. When a
`%` is encountered, the **next** character is read and passed to an internal
router, `ft_vprintf`, which compares it against the known specifiers and calls
the matching helper. Each helper consumes the appropriate argument from the
`va_list` and returns how many characters it printed; these counts are summed so
that `ft_printf` can return the total length, exactly like the real `printf`.

A guard (`if (!format[i]) break;`) protects against a format string that ends on
a lone `%`, preventing a read past the end of the string. If an unknown
specifier follows `%`, the `%` and the character are both printed literally.

This **single-pass dispatch** design was chosen because it is simple, runs in
`O(n)` over the length of the format string, and keeps each data type in its own
small, testable function. Output goes directly through `write(1, ...)` via
`ft_putchar`, avoiding any need for `printf` or buffering.

### Number conversion — recursion

Converting an integer to its textual representation faces a classic ordering
problem: arithmetic naturally extracts digits from least significant to most
significant (`n % base`), which is the reverse of the order we need to print
them. Two common solutions exist:

1. Store the digits in a buffer and print it backwards.
2. Use **recursion** to reach the most significant digit first and print on the
   way back up the call stack.

This project uses **recursion** (`ft_putunbr`, `ft_splithex`, `ft_splitptr`).
The function recurses on `n / base` until the highest-order digit is reached,
prints it, and then prints the remaining digits as the stack unwinds. This
avoids allocating any buffer, keeps the code compact, and the recursion depth is
bounded by the number of digits (at most ~10 for a 32-bit integer, ~16 for a
64-bit pointer), so stack usage is negligible.

### Edge cases handled

- **`INT_MIN` (`-2147483648`)**: negating this value overflows a signed `int`
  (its positive counterpart does not fit in `int`). `ft_putnbr` special-cases it
  by printing the literal string `"-2147483648"`, then converts other negatives
  by printing the sign and casting to `unsigned int` before delegating to
  `ft_putunbr`.
- **`NULL` string**: `ft_putstr` prints `"(null)"`, matching `printf`'s
  behaviour on most systems.
- **`NULL` pointer**: `ft_printptr` prints `"(nil)"`.
- **Zero**: the integer and hexadecimal helpers explicitly print `0`, since the
  digit-extraction loops would otherwise produce nothing for a value of `0`.

### Why a static library?

The subject requires the deliverable to be a static archive (`libftprintf.a`)
rather than an executable, so that `ft_printf` can be reused as a building block
by future 42 projects. The `Makefile` assembles the compiled object files with
`ar rcs`.

## Resources

Classic references used while working on this project:

- **`man 3 printf`** — the reference specification for the original function's
  behaviour and return value.
- **`man 3 stdarg`** — documentation of `va_list`, `va_start`, `va_arg` and
  `va_end`, the core of any variadic function.
- *The C Programming Language* (Kernighan & Ritchie) — sections on variadic
  functions and the standard I/O library.
- [cppreference — `printf`](https://en.cppreference.com/w/c/io/fprintf) — format
  specifier reference.
- [cppreference — Variadic functions](https://en.cppreference.com/w/c/variadic)
  — details on argument promotion and `<stdarg.h>`.

### Use of AI

AI assistance was used in the following, limited ways:
- **Documentation**: drafting and structuring this `README.md`.
- **Understanding concepts**: clarifying how variadic functions and default
  argument promotions work, and reasoning about the `INT_MIN` overflow edge case.
- **Review**: sanity-checking edge cases (`NULL` strings/pointers, value `0`).

The implementation logic, design decisions, and code were written and tested by
the author; AI was used as a learning and documentation aid rather than to
generate the core solution.