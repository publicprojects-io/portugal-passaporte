# PublicProjects.PortugalPassaporte

Validate the **National Passport Number** of **Portugal** — Passaporte (Portugal) — in C#.

- No runtime dependencies.
- One function to check a value, one type to carry a checked value.
- Every error names the rule that failed.
- Rules and worked examples are written down in a [specification](spec/index.md).
- The C# twin of the Rust crate [`portugal-passaporte`](https://github.com/publicprojects-io/portugal-passaporte/tree/main/implementations/rust): same rules, same results.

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
dotnet add package PublicProjects.PortugalPassaporte
```

The package targets .NET 8 or later. Everything is in the `PublicProjects` namespace, under names unique to this identifier, so it can be used alongside the other identifier packages of this family.

## Quick start

```csharp
using PublicProjects;

// A well-formed value passes.
PortugalPassaporte.Validate("C123456"); // null
PortugalPassaporte.IsValid("C123456"); // true

// A malformed value fails with the rule it broke.
PortugalPassaporte.Validate("\u00a7123456"); // PortugalPassaporteError.Characters
```

## Tutorial

### 1. Validate what the user typed

```csharp
using PublicProjects;
using Xunit;

var typed = "C123456";
if (PortugalPassaporte.Validate(typed) is null)
{
    // Accept the value.
}
Assert.True(PortugalPassaporte.IsValid(typed));
```

### 2. Tell the user what is wrong

```csharp
using PublicProjects;
using Xunit;

static string Message(PortugalPassaporteError error) => error switch
{
        PortugalPassaporteError.Characters => "This number contains characters that are not allowed.",
        PortugalPassaporteError.Length => "This number has the wrong number of characters.",
        PortugalPassaporteError.Checksum => "This number looks mistyped: its check digit does not match.",
        PortugalPassaporteError.Date => "The date of birth in this number is not a real date.",
        PortugalPassaporteError.Structure => "This number does not follow the issuing rules.",
    _ => "This number is not valid.",
};

var error = PortugalPassaporte.Validate("\u00a7123456");
Assert.Equal("This number contains characters that are not allowed.", error is { } e ? Message(e) : "");
```

### 3. Keep the validated value

```csharp
using PublicProjects;
using Xunit;

static string Record(PortugalPassaporte id) => $"stored {id.Value.Length} characters";

var id = PortugalPassaporte.Parse("C123456");
Assert.Equal("C123456", id.Value);
Assert.Equal("stored 7 characters", Record(id));
```

### 4. Normalize before storing

```csharp
using PublicProjects;
using Xunit;

Assert.Equal("C123456", PortugalPassaporte.Compact("C123456"));
```

### 5. Check many values at once

```csharp
using PublicProjects;
using Xunit;

string[] inputs = ["C123456", "\u00a7123456", ""];
var accepted = inputs.Where(PortugalPassaporte.IsValid).ToArray();
Assert.Equal(new[] { "C123456" }, accepted);

var problems = inputs.Select(PortugalPassaporte.Validate).Where(error => error is not null).ToArray();
Assert.Equal(2, problems.Length);
```

### 6. Catch an invalid value

```csharp
using PublicProjects;
using Xunit;

var thrown = Assert.Throws<PortugalPassaporteException>(() => PortugalPassaporte.Parse("\u00a7123456"));
Assert.Equal(PortugalPassaporteError.Characters, thrown.Error);
Assert.False(PortugalPassaporte.TryParse("\u00a7123456", out _));
```

## Examples

Every row below is a test in this package.

| Input | Result |
|---|---|
| `C123456` | `null` |
| `C12345` | `PortugalPassaporteError.Length` |
| `0123456` | `PortugalPassaporteError.Structure` |
| `§123456` | `PortugalPassaporteError.Characters` |

## Format

1 letter [A-Z] and 6 digits [0-9].

## Validation rules

One upper-case letter followed by six digits. No check digit is published.

The rules run in order, and the first one broken is reported:

| Kind | Meaning for this identifier | Example input |
|---|---|---|
| `PortugalPassaporteError.Characters` | a character outside the identifier's alphabet, such as a letter where only digits belong, a lower-case letter, or a symbol | `§123456` |
| `PortugalPassaporteError.Length` | too few or too many characters once separators are removed | `C12345` |
| `PortugalPassaporteError.Structure` | a rule of the scheme is broken, such as an unassigned prefix, a reserved block, a region code that does not exist, or a serial that is never issued | `0123456` |

Nothing is repaired: a value is never trimmed, padded, re-cased or guessed. A value that breaks a
rule is reported, so the person who typed it can correct it.

## API

| Item | Purpose |
|---|---|
| `PortugalPassaporte.Validate(string) : PortugalPassaporteError?` | Check a value; on failure, name the rule it broke. |
| `PortugalPassaporte.IsValid(string?) : bool` | Check a value when only yes or no matters. |
| `PortugalPassaporte.Compact(string) : string` | The normalized form that is validated and stored. |
| `PortugalPassaporte` | A validated value: `Parse` (throws), `TryParse`, `Value`, `ToString`, equality; implements `IParsable`. |
| `PortugalPassaporteError` | `Characters`, `Length`, `Checksum`, `Date`, `Structure`. |
| `PortugalPassaporte.Describe(PortugalPassaporteError) : string` | A fixed description of each error kind. |
| `PortugalPassaporteException` | Thrown by `Parse`; `Error` names the rule. Extends `FormatException`. |

A null string is a programming error, not invalid data: `Validate`, `Compact` and `Parse` throw `ArgumentNullException`, while `IsValid` and `TryParse` return false. Full documentation is in the XML documentation comments.

## Design

- **Specification first.** [spec/index.md](spec/index.md) is the contract. A change to a rule
  changes the spec, the code, the XML documentation and the tests together.
- **Report, never repair.** Invalid input is reported, not corrected.
- **Total.** Validation returns for every string, including empty strings and any Unicode. A
  test feeds it multi-byte characters at every position.
- **Standalone.** No runtime dependencies, and no code shared with the other identifier
  packages in its family: it carries its own copy of every helper it uses.
- **Strict.** Nullable reference types, warnings as errors, and the recommended .NET analyzers; trimming- and AOT-compatible.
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
dotnet test     # unit tests, worked examples and the README examples
dotnet pack -c Release
```

## References

- [Portuguese passport](https://en.wikipedia.org/wiki/Portuguese_passport)
- [Specification](spec/index.md)
- Lily Design System `portugal-passaporte-input` and `portugal-passaporte-view` components, whose documented format
  and validator this package follows.

## License

MIT, Apache-2.0, BSD-3-Clause, GPL-2.0-only, GPL-3.0-only, OGL-UK-3.0, CC-BY-SA-4.0; see [LICENSE.md](LICENSE.md).
