# portugal-passaporte-with-python

Validate the **National Passport Number** of **Portugal** — Passaporte (Portugal) — in Python.

- No runtime dependencies.
- One function to check a value, one type to carry a checked value.
- Every error names the rule that failed.
- Rules and worked examples are written down in a [specification](spec/index.md).
- The Python twin of the Rust crate [`portugal-passaporte`](https://github.com/publicprojects-io/portugal-passaporte/tree/main/implementations/rust): same rules, same results.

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

```sh
pip install publicprojects-portugal-passaporte
```

The package needs Python 3.10 or later and has no dependencies. Import it as `publicprojects_portugal_passaporte`; it ships type information (`py.typed`), so mypy and other type checkers see its full API.

## Quick start

```python
from publicprojects_portugal_passaporte import ErrorKind, is_valid, validate

# A well-formed value passes.
validate("C123456")  # None
is_valid("C123456")  # True

# A malformed value fails with the rule it broke.
validate("§123456") is ErrorKind.CHARACTERS  # True
```

## Tutorial

### 1. Validate what the user typed

```python
from publicprojects_portugal_passaporte import is_valid, validate

typed = "C123456"
if validate(typed) is None:
    # Accept the value.
    pass
assert is_valid(typed)
```

### 2. Tell the user what is wrong

```python
from publicprojects_portugal_passaporte import ErrorKind, validate

messages = {
    ErrorKind.CHARACTERS: "This number contains characters that are not allowed.",
    ErrorKind.LENGTH: "This number has the wrong number of characters.",
    ErrorKind.CHECKSUM: "This number looks mistyped: its check digit does not match.",
    ErrorKind.DATE: "The date of birth in this number is not a real date.",
    ErrorKind.STRUCTURE: "This number does not follow the issuing rules.",
}

error = validate("§123456")
assert error is not None
assert messages[error] == "This number contains characters that are not allowed."
```

### 3. Keep the validated value

```python
from publicprojects_portugal_passaporte import PortugalPassaporte

number = PortugalPassaporte.parse("C123456")
assert number.value == "C123456"
assert str(number) == "C123456"
assert f"stored {len(number.value)} characters" == "stored 7 characters"
```

### 4. Normalize before storing

```python
from publicprojects_portugal_passaporte import compact

assert compact("C123456") == "C123456"
```

### 5. Check many values at once

```python
from publicprojects_portugal_passaporte import is_valid, validate

inputs = ["C123456", "§123456", ""]
accepted = [value for value in inputs if is_valid(value)]
assert accepted == ["C123456"]

problems = sum(1 for value in inputs if validate(value) is not None)
assert problems == 2
```

### 6. Catch an invalid value

```python
from publicprojects_portugal_passaporte import ErrorKind, IdentifierError, PortugalPassaporte

try:
    PortugalPassaporte.parse("§123456")
except IdentifierError as error:
    assert error.kind is ErrorKind.CHARACTERS
    assert str(error) == ErrorKind.CHARACTERS.description
else:
    raise AssertionError("expected IdentifierError")

assert PortugalPassaporte.try_parse("§123456") is None
```

## Examples

Every row below is a test in this package.

| Input | Result |
|---|---|
| `C123456` | `None` |
| `C12345` | `ErrorKind.LENGTH` |
| `0123456` | `ErrorKind.STRUCTURE` |
| `§123456` | `ErrorKind.CHARACTERS` |

## Format

1 letter [A-Z] and 6 digits [0-9].

## Validation rules

One upper-case letter followed by six digits. No check digit is published.

The rules run in order, and the first one broken is reported:

| Kind | Meaning for this identifier | Example input |
|---|---|---|
| `ErrorKind.CHARACTERS` | a character outside the identifier's alphabet, such as a letter where only digits belong, a lower-case letter, or a symbol | `§123456` |
| `ErrorKind.LENGTH` | too few or too many characters once separators are removed | `C12345` |
| `ErrorKind.STRUCTURE` | a rule of the scheme is broken, such as an unassigned prefix, a reserved block, a region code that does not exist, or a serial that is never issued | `0123456` |

Nothing is repaired: a value is never trimmed, padded, re-cased or guessed. A value that breaks a
rule is reported, so the person who typed it can correct it.

## API

| Item | Purpose |
|---|---|
| `validate(value: str) -> ErrorKind | None` | Check a value; on failure, name the rule it broke. |
| `is_valid(value: str) -> bool` | Check a value when only yes or no matters. |
| `compact(value: str) -> str` | The normalized form that is validated and stored. |
| `PortugalPassaporte` | A validated, immutable value: `PortugalPassaporte(value)` or `PortugalPassaporte.parse(value)` (raise `IdentifierError`), `PortugalPassaporte.try_parse(value)` (returns `None`), `.value`, `str()`; equality, hashing and ordering use the compact form. |
| `ErrorKind` | Enum `CHARACTERS`, `LENGTH`, `CHECKSUM`, `DATE`, `STRUCTURE`; `.description` gives a fixed description. |
| `IdentifierError` | Raised by `parse`; `.kind` names the rule. Subclass of `ValueError`. |

A value that is not a `str` is a programming error, not invalid data: every function raises `TypeError` for it. Full documentation is in the docstrings (`help(publicprojects_portugal_passaporte)`).

## Design

- **Specification first.** [spec/index.md](spec/index.md) is the contract. A change to a rule
  changes the spec, the code, the docstrings and the tests together.
- **Report, never repair.** Invalid input is reported, not corrected.
- **Total.** Validation returns for every string, including empty strings and any Unicode. A
  test feeds it multi-byte characters at every position.
- **Standalone.** No runtime dependencies, and no code shared with the other identifier
  packages in its family: it carries its own copy of every helper it uses.
- **Strict.** Fully typed (`mypy --strict`), `ruff` clean; ASCII-only character tests (never `str.isdigit`, which accepts other scripts), as the Rust crate's byte tests.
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
pytest                  # unit tests, worked examples and the README examples
mypy                    # strict type check of src and tests
ruff check && ruff format --check
```

## References

- [Portuguese passport](https://en.wikipedia.org/wiki/Portuguese_passport)
- [Specification](spec/index.md)
- Lily Design System `portugal-passaporte-input` and `portugal-passaporte-view` components, whose documented format
  and validator this package follows.

## License

MIT, Apache-2.0, BSD-3-Clause, GPL-2.0-only, GPL-3.0-only, OGL-UK-3.0, CC-BY-SA-4.0; see [LICENSE.md](LICENSE.md).
