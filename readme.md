# Scanner
`Scanner` is a C++ header only text scanning class. it's main dependencies are `std::string`, `std::vector` and `std::string_view` and is written in under 500 hundred lines of code.

# What is a scanner?
Simply put, a scanner is tool for reading a buffer of characters. It prevents you from reading out of bounds and provides methods for iterating over the string and identifying characters. A scanner is useful for writing lexers and parsers.

# Usage

Example of setup of the `Scanner` class:
```cpp
#include "scanner.h"

Scanner scan("x = 10 + 20");
```

The scanner is initialised with a string view to the source string you provide it

## Iterators
The scanner object keeps track of the current position in the source text and positions are represented by iterators. Iterators are returned by `scan.current()`, `scan.peek()`, `scan.begin()` and `scan.end()`.

You might want to store iterators from time to time so you can use them later:
```cpp
// loop while not at the end of the source string
while (scan)
{
    auto it = scan.current();

    // advance one character
    scan++;

    // now: it != scan.current()
}
```

These are some of the various methods and operators of an iterator that might be useful:

- `it == sequence` / `it != sequence` - check if the text following the iterator match the `sequence` text
- `it[char_set]` - is the character at the iterator one of the characters in `char_set`?
- `operator bool()` - is the iterator past the end / on a NUL terminator character? eg. `if (it) { ... }`
- `*it` - get the character at the iterator position
- `it.slice()` - get a string slice between the scanner's current index and this iterator's index
- `it.index()` - the index of the iterator in the source string
- `it.get_location()` - get the line, column numbers and index of a particular iterator 


## Methods to match and skip

All of the following methods in the `Scanner` class match against the characters at the current read index and return `true` only if they matched and advanced the scanner index.

| Name | Description |
|--------|-----------|
| `skip_char(view_type char_set)` | Skip the current character if it is one of `char_set` |
| `skip_char(value_type c)` | Skip the current character if it equals `c` |
| `skip_char(value_type c1, value_type c2)` | Skip the current character if it lies within the range `[c1, c2]` (order does not matter) |
| `skip_char_outside(view_type char_set)` | Skip the current character if it is *not* in `char_set` (and not NUL) |
| `skip_char_outside(value_type c)` | Skip the current character if it is not `c` |
| `skip_char_outside(value_type c1, value_type c2)` | Skip the current character if it is outside the range `[c1, c2]` |
| `skip_sequence(view_type sequence)` | Skip `sequence` if the characters in front of the scanner match |

## Tips and tricks

### To skip multiple characters - use a `while` loop

Each `skip_*` call advances by **at most one** character and returns whether it matched. To skip  several characters, wrap the call in a `while` loop:

```cpp
// skip all spaces and tabs
while (scan.skip_char(" \t")) {}

// skip everything up to (but not including) the next '/'
while (scan.skip_char_outside("/")) {}

// consume a consecutive digits
while (scan.skip_char('0', '9')) {}
```

Using a saved iterator and `slice()` to capture the text that was skipped:

```cpp
auto begin = scan.current();

while (scan.skip_char_outside(" "));

std::string_view word = begin.slice(); // everything between begin and now
```

### Chain skips with `&&` and `||`

Since every `skip_*` method returns `bool`, calls can be chained with logical operators.

For example,
```cpp
// consume an identifier made of letters
while (scan.skip_char('A', 'Z') || scan.skip_char('a', 'z')) {}
```

and

```cpp
if (scan.skip_sequence("0x") && scan.skip_char('0', '9')) {
    // the scanner the consumed the "0x" and the digit
}
```

## Examples
Take a look at `tests/expression_lexer.cpp` and `example.cpp`.
