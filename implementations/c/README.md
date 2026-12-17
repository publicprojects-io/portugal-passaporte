# portugal-passaporte-with-c

Validate the **National Passport Number** of **Portugal** — Passaporte (Portugal) — in C.

- No runtime dependencies.
- One function to check a value, one type to carry a checked value.
- Every error names the rule that failed.
- Rules and worked examples are written down in a [specification](spec/index.md).
- The C twin of the Rust crate [`portugal-passaporte`](https://github.com/publicprojects-io/portugal-passaporte/tree/main/implementations/rust): same rules, same results.

## Introduction

Uniform optical-model passport identified by one letter and six digits — position 1 is a letter [A-Z] and positions 2–7 are digits [0-9].

**Where to find it:** Portuguese passport, printed on the data page and in the machine-readable zone.

| | |
|---|---|
| Country | Portugal, ISO 3166 code `PT` |
| Identifier | National Passport Number |
| Native name | Passaporte |
| Check digit | none published; format rules only |

People mistype identifiers. A check digit, where the scheme has one, catches most single-digit
mistakes and swapped neighbours; format and date rules catch much of the rest. Validating at
the point of entry turns a silent data-quality problem into an immediate, specific message.

Validation is not verification. A valid value is well formed; only the issuing authority can say
whether it was issued, and to whom.

## Installation

Copy `include/portugal_passaporte.h` and `src/portugal_passaporte.c` into your project, or build the static library:

```sh
make            # build/libportugal_passaporte.a
make test       # unit tests, worked examples, README examples, and a sanitizer run
```

or with CMake:

```sh
cmake -S . -B build/cmake && cmake --build build/cmake && ctest --test-dir build/cmake
```

The library needs a C11 compiler and nothing else: no allocation in the common case, no global state, no locale. Include it as `#include "portugal_passaporte.h"`.

## Quick start

```c
#include "portugal_passaporte.h"

/* A well-formed value passes. */
portugal_passaporte_validate("C123456"); /* PORTUGAL_PASSAPORTE_OK */
portugal_passaporte_is_valid("C123456"); /* true */

/* A malformed value fails with the rule it broke. */
portugal_passaporte_validate("§123456"); /* PORTUGAL_PASSAPORTE_CHARACTERS */
```

## Tutorial

### 1. Validate what the user typed

```c
#include <assert.h>
#include "portugal_passaporte.h"

void example_validate(void) {
    const char *typed = "C123456";
    if (portugal_passaporte_validate(typed) == PORTUGAL_PASSAPORTE_OK) {
        /* Accept the value. */
    }
    assert(portugal_passaporte_is_valid(typed));
}
```

### 2. Tell the user what is wrong

```c
#include <assert.h>
#include <string.h>
#include "portugal_passaporte.h"

static const char *message(portugal_passaporte_result result) {
    switch (result) {
    case PORTUGAL_PASSAPORTE_OK:
        return "";
    case PORTUGAL_PASSAPORTE_CHARACTERS:
        return "This number contains characters that are not allowed.";
    case PORTUGAL_PASSAPORTE_LENGTH:
        return "This number has the wrong number of characters.";
    case PORTUGAL_PASSAPORTE_CHECKSUM:
        return "This number looks mistyped: its check digit does not match.";
    case PORTUGAL_PASSAPORTE_DATE:
        return "The date of birth in this number is not a real date.";
    case PORTUGAL_PASSAPORTE_STRUCTURE:
        return "This number does not follow the issuing rules.";
    }
    return "This number is not valid.";
}

void example_message(void) {
    assert(strcmp(message(portugal_passaporte_validate("§123456")), "This number contains characters that are not allowed.") == 0);
}
```

### 3. Keep the validated value

```c
#include <assert.h>
#include <string.h>
#include "portugal_passaporte.h"

void example_parse(void) {
    portugal_passaporte_value id;
    if (portugal_passaporte_parse("C123456", &id) == PORTUGAL_PASSAPORTE_OK) {
        /* id.compact holds the compact form, ready to store. */
        assert(strcmp(id.compact, "C123456") == 0);
    }
}
```

### 4. Normalize before storing

```c
#include <assert.h>
#include <string.h>
#include "portugal_passaporte.h"

void example_compact(void) {
    char out[64];
    /* Returns the length the compact form needs, like snprintf. */
    size_t needed = portugal_passaporte_compact("C123456", out, sizeof out);
    assert(needed < sizeof out);
    assert(strcmp(out, "C123456") == 0);
}
```

### 5. Check many values at once

```c
#include <assert.h>
#include "portugal_passaporte.h"

void example_many(void) {
    const char *inputs[] = {"C123456", "§123456", ""};
    size_t accepted = 0;
    size_t problems = 0;
    for (size_t i = 0; i < sizeof inputs / sizeof inputs[0]; i++) {
        if (portugal_passaporte_is_valid(inputs[i])) {
            accepted++;
        } else {
            problems++;
        }
    }
    assert(accepted == 1 && problems == 2);
}
```

### 6. Describe an invalid value

```c
#include <assert.h>
#include <string.h>
#include "portugal_passaporte.h"

void example_describe(void) {
    portugal_passaporte_result result = portugal_passaporte_validate("§123456");
    assert(result == PORTUGAL_PASSAPORTE_CHARACTERS);
    /* The description names the rule; it never contains any part of the input. */
    assert(strcmp(portugal_passaporte_describe(result), "characters that cannot appear in this identifier") == 0);
}
```

## Examples

Every row below is a test in this package.

| Input | Result |
|---|---|
| `C123456` | `PORTUGAL_PASSAPORTE_OK` |
| `C12345` | `PORTUGAL_PASSAPORTE_LENGTH` |
| `0123456` | `PORTUGAL_PASSAPORTE_STRUCTURE` |
| `§123456` | `PORTUGAL_PASSAPORTE_CHARACTERS` |

## Format

1 letter [A-Z] and 6 digits [0-9].

## Validation rules

One upper-case letter followed by six digits. No check digit is published.

The rules run in order, and the first one broken is reported:

| Kind | Meaning for this identifier | Example input |
|---|---|---|
| `PORTUGAL_PASSAPORTE_CHARACTERS` | a character outside the identifier's alphabet, such as a letter where only digits belong, a lower-case letter, or a symbol | `§123456` |
| `PORTUGAL_PASSAPORTE_LENGTH` | too few or too many characters once separators are removed | `C12345` |
| `PORTUGAL_PASSAPORTE_STRUCTURE` | a rule of the scheme is broken, such as an unassigned prefix, a reserved block, a region code that does not exist, or a serial that is never issued | `0123456` |

Nothing is repaired: a value is never trimmed, padded, re-cased or guessed. A value that breaks a
rule is reported, so the person who typed it can correct it.

## API

| Item | Purpose |
|---|---|
| `portugal_passaporte_result portugal_passaporte_validate(const char *value)` | Check a value: `PORTUGAL_PASSAPORTE_OK`, or the kind of the first rule it broke. |
| `bool portugal_passaporte_is_valid(const char *value)` | Check a value when only yes or no matters. |
| `size_t portugal_passaporte_compact(const char *value, char *out, size_t out_size)` | Write the normalized form that is validated and stored; returns the length it needs, like `snprintf`. |
| `portugal_passaporte_validate_n`, `portugal_passaporte_is_valid_n`, `portugal_passaporte_compact_n` | The same, for a string given by pointer and length (which may hold NUL bytes). |
| `portugal_passaporte_result portugal_passaporte_parse(const char *value, portugal_passaporte_value *out)` | Validate and keep the compact form in a `portugal_passaporte_value`. |
| `const char *portugal_passaporte_describe(portugal_passaporte_result result)` | A short description of the rule, which never contains any part of the input. |
| `portugal_passaporte_result` | `PORTUGAL_PASSAPORTE_OK` (0), `PORTUGAL_PASSAPORTE_CHARACTERS`, `PORTUGAL_PASSAPORTE_LENGTH`, `PORTUGAL_PASSAPORTE_CHECKSUM`, `PORTUGAL_PASSAPORTE_DATE`, `PORTUGAL_PASSAPORTE_STRUCTURE`. |

Every function is total over NUL-terminated strings, of any length and any bytes, and never reads or writes out of bounds. A `NULL` value is rejected as `PORTUGAL_PASSAPORTE_CHARACTERS` (and compacts to the empty string). Every public symbol starts with `portugal_passaporte_` or `PORTUGAL_PASSAPORTE_`, so this library links together with the other libraries of its family. Full documentation is in the Doxygen comments of `include/portugal_passaporte.h`.

## Design

- **Specification first.** [spec/index.md](spec/index.md) is the contract. A change to a rule
  changes the spec, the code, the Doxygen comments and the tests together.
- **Report, never repair.** Invalid input is reported, not corrected.
- **Total.** Validation returns for every string, including empty strings and any Unicode. A
  test feeds it multi-byte characters at every position.
- **Standalone.** No runtime dependencies, and no code shared with the other identifier
  packages in its family: it carries its own copy of every helper it uses.
- **Strict.** Built with `-std=c11 -Wall -Wextra -Wpedantic -Werror -Wconversion -Wsign-conversion`, and tested under AddressSanitizer and UndefinedBehaviorSanitizer; byte-level ASCII tests, as the Rust crate's.
- **No allocation in the common case.** The compact form is built in a 256-byte stack buffer; only a compact form longer than that (far beyond any identifier) is built on the heap, so even a very long string gets exactly the Rust crate's answer.
- **Same as Rust.** Results match the Rust crate `portugal-passaporte` for every input.

## Privacy and security

A national identifier is personal data, and in many countries a sensitive one. Validate it where
it is entered; store it only where it is needed; keep it out of logs, URLs, analytics and error
messages. This package never logs, stores or transmits anything, and its errors carry no part
of the input.

## Limitations

- A valid value is well formed, not necessarily issued, current or belonging to the person who
  presents it. Only the issuing authority can confirm that.
- Only published rules are applied. This scheme publishes no check-digit algorithm, so format rules are all that can be checked.
- Rules follow the scheme as documented in the references below; issuing practice can change.

## Development

```sh
make test    # unit tests, worked examples, README examples, sanitizer run
make clean
```

## References

- [Portuguese passport](https://en.wikipedia.org/wiki/Portuguese_passport)
- [Specification](spec/index.md)
- Lily Design System `portugal-passaporte-input` and `portugal-passaporte-view` components, whose documented format
  and validator this package follows.

## License

MIT, Apache-2.0, BSD-3-Clause, GPL-2.0-only, GPL-3.0-only, OGL-UK-3.0, CC-BY-SA-4.0; see [LICENSE.md](LICENSE.md).
