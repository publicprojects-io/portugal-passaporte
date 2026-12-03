# Spec: National Passport Number (Portugal) — C

- **Package**: `portugal-passaporte-with-c`
- **Source**: [`src/portugal_passaporte.c`](../src/portugal_passaporte.c)
- **Status**: implemented
- **Twin**: the Rust crate `portugal-passaporte`, whose spec has the same rules and worked examples
- **Rules source**: Lily Design System `portugal-passaporte` components and validator; [Portuguese passport](https://en.wikipedia.org/wiki/Portuguese_passport)

This file is the contract for the package and the source of truth. Where the code, the
Doxygen comments, the README or the tests disagree with it, this file wins: fix the other file, or
change this spec on purpose and bring the others, and the Rust twin, into line in the same change.

## Identifier

| | |
|---|---|
| Country | Portugal |
| ISO 3166 code | `PT` |
| Identifier | National Passport Number |
| Native name | Passaporte |
| Check digit | none published |

Uniform optical-model passport identified by one letter and six digits — position 1 is a letter [A-Z] and positions 2–7 are digits [0-9].

Where a person finds it: Portuguese passport, printed on the data page and in the machine-readable zone.

## Format

1 letter [A-Z] and 6 digits [0-9].

## Normalization

### `size_t portugal_passaporte_compact(const char *value, char *out, size_t out_size)`

- The identifier with its separators (space, dot, dash, slash) removed; nothing else is touched.
- Total over strings; `NULL` compacts to the empty string; returns the full length and writes at most `out_size` bytes, NUL included.
- Idempotent: `compact(compact(x)) == compact(x)`.

| Input | `compact` |
|---|---|
| `C123456` | `C123456` |

## Contract

### `portugal_passaporte_result portugal_passaporte_validate(const char *value)`

- Validates the compact form; therefore validating `x` and validating `compact(x)` agree.
- Rules: One upper-case letter followed by six digits. No check digit is published.
- The rules are tried in this order and the first broken is returned:

1. `PORTUGAL_PASSAPORTE_CHARACTERS`: a character outside the identifier's alphabet, such as a letter where only digits belong, a lower-case letter, or a symbol.
2. `PORTUGAL_PASSAPORTE_LENGTH`: too few or too many characters once separators are removed.
3. `PORTUGAL_PASSAPORTE_STRUCTURE`: a rule of the scheme is broken, such as an unassigned prefix, a reserved block, a region code that does not exist, or a serial that is never issued.

- Nothing is repaired: no trimming to length, padding, re-casing or guessing.
- `PORTUGAL_PASSAPORTE_OK` means well formed, not issued.
- For every string, the result is the same as the Rust crate's `validate`
  (`Ok(())` ↔ `PORTUGAL_PASSAPORTE_OK`, `Err(Error::K)` ↔ `PORTUGAL_PASSAPORTE_K`).

- `portugal_passaporte_validate` returns `PORTUGAL_PASSAPORTE_OK` (zero) or exactly one of the five error kinds; `NULL` gives `PORTUGAL_PASSAPORTE_CHARACTERS`.
- `portugal_passaporte_is_valid(x)` is true exactly when `portugal_passaporte_validate(x)` is `PORTUGAL_PASSAPORTE_OK`.
- `portugal_passaporte_compact(x, out, size)` returns the length of the compact form and, when `out` is not `NULL` and `size` is not zero, writes as much of it as fits followed by a NUL (as `snprintf` does); `out` may be `NULL` (then nothing is written).
- `portugal_passaporte_parse(x, &v)` returns what `portugal_passaporte_validate(x)` returns; on `PORTUGAL_PASSAPORTE_OK`, `v.compact` holds the compact form, otherwise the empty string.
- `portugal_passaporte_describe(k)` returns the fixed description of `k`, the same text as the Rust crate's `Display`.

### Error kinds

| Kind | Description | Reachable in this package |
|---|---|---|
| `PORTUGAL_PASSAPORTE_CHARACTERS` | `characters that cannot appear in this identifier` | yes |
| `PORTUGAL_PASSAPORTE_LENGTH` | `the wrong number of characters` | yes |
| `PORTUGAL_PASSAPORTE_CHECKSUM` | `the check digit or check letter does not match` | no |
| `PORTUGAL_PASSAPORTE_DATE` | `an embedded date that is not a real calendar date` | no |
| `PORTUGAL_PASSAPORTE_STRUCTURE` | `a structural rule of the scheme is broken` | yes |

No error carries any part of the input.

## Worked examples

Each row is asserted by the package's tests, and by the Rust twin's.

| Input | Result |
|---|---|
| `C123456` | `PORTUGAL_PASSAPORTE_OK` |
| `C12345` | `PORTUGAL_PASSAPORTE_LENGTH` |
| `0123456` | `PORTUGAL_PASSAPORTE_STRUCTURE` |
| `§123456` | `PORTUGAL_PASSAPORTE_CHARACTERS` |

## Invariants

- Pure: no I/O, no global state, no locale; the same input always gives the same result.
- Total: no string makes validation fail with anything other than an error kind, including empty
  strings, multi-byte characters at any position and strings of any length.
- No runtime dependencies, no code shared with other packages.
- Errors never echo the input.

## Out of scope

- Whether the identifier was issued, is current, or belongs to a particular person.
- Formatting an identifier for display with separators.
- Other identifiers issued by the same authority with a different shape.

## Change workflow

A change to a rule, a signature or an error condition updates, together and in the same change:

1. this file, and the Rust twin's spec;
2. the code in `src/portugal_passaporte.c`, and the Rust twin's;
3. the Doxygen comments and the README;
4. the tests, including the worked examples table above.

## References

- [Portuguese passport](https://en.wikipedia.org/wiki/Portuguese_passport)
- Lily Design System `portugal-passaporte-input` and `portugal-passaporte-view` component documentation.
