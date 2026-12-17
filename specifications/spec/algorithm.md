---
title: "Algorithm: National Passport Number (Portugal)"
identifier: portugal-passaporte
version: 0.1.0
status: accepted
---

# Algorithm: National Passport Number (Portugal)

This document defines `validate` and `compact` exactly. It is written from the reference
implementation, the Rust crate [`portugal-passaporte`](https://github.com/publicprojects-io/portugal-passaporte/tree/main/implementations/rust) (validator `portugal-passaporte`), and
its comments; an implementation that follows it gives the same result as the Rust crate for every
input ([REQ-11](requirements.md#req-11)).

## Conventions

- Strings are sequences of characters (Unicode scalar values). `len(s)` is the number of
  **bytes** of the UTF-8 encoding of `s`; once a step has established that `s` is all ASCII,
  bytes and characters coincide. Where a length is measured before the ASCII check, the steps
  say so.
- Positions are 0-based. `s[i]` is the character at position `i`; `s[a..b]` is the characters
  at positions `a` to `b - 1`; `s[a..]` runs to the end.
- `report K` stops and returns the error kind `K`; `accept` stops and returns success. `x mod n`
  is the non-negative remainder. Integer arithmetic is exact unless a step says otherwise.
- `code(c)` is the code point of a character; `utf8(s)` is the sequence of bytes of the UTF-8
  encoding of `s`. Character tests are ASCII-only: a digit is `0`-`9`,
  an upper-case letter is `A`-`Z`, and no other Unicode digit or letter qualifies.
- Helpers called by name are defined in [Helpers](#helpers) at the end.

## Overview

```text
function validate(value):
    return validate_compact(compact(value))

function is_valid(value):
    return validate(value) is success
```

Normalization: `compact(value) = strip_separators(value)`: every space, full stop `.`, hyphen-minus `-` and solidus `/` is removed; nothing else is touched. See [strip_separators](#strip_separators).

Summary of the rules: One upper-case letter followed by six digits. No check digit is published.

The error kinds this identifier can report, in the order its rules first reach them:

1. `Characters`: a character outside the identifier's alphabet, such as a letter where only digits belong, a lower-case letter, or a symbol.
2. `Length`: too few or too many characters once separators are removed.
3. `Structure`: a rule of the scheme is broken, such as an unassigned prefix, a reserved block, a region code that does not exist, or a serial that is never issued.

## Steps

The input `s` is the compact form of the value (see [Normalization](format.md#normalization)).

This identifier is checked for format only: no check digit is published for Portuguese passport numbers, so no
checksum is applied.

1. **Layout.** `letters_then_digits(s, 1, 6)`: one upper-case letter followed by
   six digits. A character that is not an ASCII digit or upper-case letter (including the
   empty string) is reported as `Characters`; a length other than 7 as `Length`; a digit
   among the first one or a letter among the last six characters as `Structure`.
2. Accept.

### letters_then_digits

`letters_then_digits(s, letters, digits)` checks that `s` is exactly `letters` upper-case
letters followed by `digits` digits, in this order:

1. `is_upper_alnum(s)` must hold (non-empty, only ASCII digits and upper-case letters), else
   report `Characters`.
2. `len(s)` must equal `letters + digits`, else report `Length` (`s` is ASCII after the first
   rule, so this counts characters).
3. `is_upper(s[0..letters])` and `is_digits(s[letters..])` must both hold, else report
   `Structure`.

```text
function letters_then_digits(s, letters, digits):
    if not is_upper_alnum(s):
        report Characters                                      # Characters
    if len(s) != letters + digits:
        report Length                                          # Length
    if not (is_upper(s[..letters]) and is_digits(s[letters..])):
        report Structure                                       # Structure
    accept
```

## Pseudocode

```text
function validate_compact(s):
    letters_then_digits(s, 1, 6)                            # Characters, Length, Structure
    accept
```

## Notes

- Format only; any one upper-case letter followed by six digits is accepted.
- Lower-case letters and non-ASCII characters fail the first rule and are `Characters`.

## Helpers

The shared helpers this algorithm uses, with the same names and meaning as in the reference
implementation.

### strip_separators

`strip_separators(value) -> string`

The value with every space (U+0020), full stop `.`, hyphen-minus `-` and solidus `/` removed. Every
other character, including other whitespace and non-ASCII characters, is kept in order.

```text
function strip_separators(value):
    out = ""
    for each character c of value:
        if c is not one of ' ', '.', '-', '/':
            out = out + c
    return out
```

### is_digits

`is_digits(s) -> boolean`

True when `s` is non-empty and every character is an ASCII digit `0`-`9`.

```text
function is_digits(s):
    return len(s) > 0 and every character of s is in '0'..'9'
```

### is_upper

`is_upper(s) -> boolean`

True when `s` is non-empty and every character is an ASCII upper-case letter `A`-`Z`.

```text
function is_upper(s):
    return len(s) > 0 and every character of s is in 'A'..'Z'
```

### is_upper_alnum

`is_upper_alnum(s) -> boolean`

True when `s` is non-empty and every character is an ASCII digit or an ASCII upper-case letter.

```text
function is_upper_alnum(s):
    return len(s) > 0 and every character of s is in '0'..'9' or 'A'..'Z'
```

## Source

The reference implementation is section `portugal-passaporte` of `generator/defs/portugal-passaporte/defs/rust.rs` in the Rust
generator, emitted as the crate [`portugal-passaporte`](https://github.com/publicprojects-io/portugal-passaporte/tree/main/implementations/rust).
