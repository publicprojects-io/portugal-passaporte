# Spec: National Passport Number (Portugal) — C#

- **Package**: `PublicProjects.PortugalPassaporte`
- **Source**: [`src/PublicProjects.PortugalPassaporte/PortugalPassaporte.cs`](../src/PublicProjects.PortugalPassaporte/PortugalPassaporte.cs)
- **Status**: implemented
- **Twin**: the Rust crate `portugal-passaporte`, whose spec has the same rules and worked examples
- **Rules source**: Lily Design System `portugal-passaporte` components and validator; [Portuguese passport](https://en.wikipedia.org/wiki/Portuguese_passport)

This file is the contract for the package and the source of truth. Where the code, the
XML documentation, the README or the tests disagree with it, this file wins: fix the other file, or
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

### `PortugalPassaporte.Compact(string value) : string`

- The identifier with its separators (space, dot, dash, slash) removed; nothing else is touched.
- Total over strings; throws `ArgumentNullException` only for null.
- Idempotent: `Compact(Compact(x)) == Compact(x)`.

| Input | `compact` |
|---|---|
| `C123456` | `C123456` |

## Contract

### `PortugalPassaporte.Validate(string value) : PortugalPassaporteError?`

- Validates the compact form; therefore validating `x` and validating `compact(x)` agree.
- Rules: One upper-case letter followed by six digits. No check digit is published.
- The rules are tried in this order and the first broken is returned:

1. `PortugalPassaporteError.Characters`: a character outside the identifier's alphabet, such as a letter where only digits belong, a lower-case letter, or a symbol.
2. `PortugalPassaporteError.Length`: too few or too many characters once separators are removed.
3. `PortugalPassaporteError.Structure`: a rule of the scheme is broken, such as an unassigned prefix, a reserved block, a region code that does not exist, or a serial that is never issued.

- Nothing is repaired: no trimming to length, padding, re-casing or guessing.
- `null` means well formed, not issued.
- For every string, the result is the same as the Rust crate's `validate`
  (`Ok(())` ↔ `null`, `Err(Error::K)` ↔ `PortugalPassaporteError.K`).

- `PortugalPassaporte.IsValid(x)` is true exactly when `Validate(x)` is null; it is false for null.
- `PortugalPassaporte.Parse(x)` throws `PortugalPassaporteException` with `Error == e` exactly when `Validate(x) == e`; otherwise it holds `Compact(x)`.
- `PortugalPassaporte.TryParse(x, out id)` returns false exactly when `Parse` would throw.
- `Value` and `ToString()` give the compact form; equality and hashing compare it.
- The constructor is private; `default` holds an empty string and was never validated.

### Error kinds

| Kind | Description | Reachable in this package |
|---|---|---|
| `PortugalPassaporteError.Characters` | `characters that cannot appear in this identifier` | yes |
| `PortugalPassaporteError.Length` | `the wrong number of characters` | yes |
| `PortugalPassaporteError.Checksum` | `the check digit or check letter does not match` | no |
| `PortugalPassaporteError.Date` | `an embedded date that is not a real calendar date` | no |
| `PortugalPassaporteError.Structure` | `a structural rule of the scheme is broken` | yes |

No error carries any part of the input.

## Worked examples

Each row is asserted by the package's tests, and by the Rust twin's.

| Input | Result |
|---|---|
| `C123456` | `null` |
| `C12345` | `PortugalPassaporteError.Length` |
| `0123456` | `PortugalPassaporteError.Structure` |
| `§123456` | `PortugalPassaporteError.Characters` |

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
2. the code in `src/PublicProjects.PortugalPassaporte/PortugalPassaporte.cs`, and the Rust twin's;
3. the XML documentation and the README;
4. the tests, including the worked examples table above.

## References

- [Portuguese passport](https://en.wikipedia.org/wiki/Portuguese_passport)
- Lily Design System `portugal-passaporte-input` and `portugal-passaporte-view` component documentation.
