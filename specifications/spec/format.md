---
title: "Format: National Passport Number (Portugal)"
identifier: portugal-passaporte
version: 0.1.1
status: accepted
---

# Format: National Passport Number (Portugal)

## Written format

1 letter [A-Z] and 6 digits [0-9].

## Rules in brief

One upper-case letter followed by six digits. No check digit is published.

The rules are defined exactly, and in order, in [algorithm.md](algorithm.md).

## Normalization

`compact(value)` returns the form that is validated and stored.

The identifier with its separators (space, dot, dash, slash) removed; nothing else is touched.

Precisely: every space (U+0020), full stop `.`, hyphen-minus `-` and solidus `/` is removed, wherever it appears; every other character, including other whitespace, letters of any case and non-ASCII characters, is kept in order. See [`strip_separators`](algorithm.md#strip_separators).

`compact` is total (it returns for every string and never fails) and idempotent
(`compact(compact(x)) == compact(x)`). It decides nothing: whether the value is acceptable is
decided by `validate`, which reads `compact(value)`.

| Example | Input | `compact(input)` |
|---|---|---|
| [CV-1](test-vectors.md#cv-1) | `C123456` | `C123456` |

## Example

`C123456` is valid; its compact form is `C123456`.
