# National Passport Number (Portugal)

Validate the **National Passport Number** of **Portugal** — Passaporte (Portugal) across
15 programming languages, backed by a single language-neutral specification.

## At a glance

| | |
|---|---|
| Country | Portugal, ISO 3166 code `PT` |
| Identifier | National Passport Number |
| Native name | Passaporte |
| Example | `C123456` (compact form `C123456`) |
| Check digit | none published; format rules only |
| Error kinds reported | `Characters`, `Length`, `Structure` |

Uniform optical-model passport identified by one letter and six digits — position 1 is a letter [A-Z] and positions 2–7 are digits [0-9].

**Where to find it:** Portuguese passport, printed on the data page and in the machine-readable zone.

## Format and validation rules

**Format:** 1 letter [A-Z] and 6 digits [0-9].

**Rules:** One upper-case letter followed by six digits. No check digit is published.

Validation is not verification: a valid value is well formed, not proof that the identifier was
issued or belongs to a particular person.

## Specification

- [Language-neutral specification](../specifications/portugal-passaporte-with-specifications/spec/index.md)
- [Algorithm (pseudocode)](../specifications/portugal-passaporte-with-specifications/spec/algorithm.md)
- [Test vectors (JSON)](../specifications/portugal-passaporte-with-specifications/test-vectors.json)
- [Portuguese passport](https://en.wikipedia.org/wiki/Portuguese_passport)

## Implementations

Every package is standalone, has zero runtime dependencies, and agrees with the Rust reference
crate on every input:

| Language | Package | Documentation | Package spec |
|---|---|---|---|
| C | [`portugal-passaporte-c`](portugal-passaporte-c/) | [README](portugal-passaporte-c/README.md) | [spec](portugal-passaporte-c/spec/index.md) |
| C++ | [`portugal-passaporte-cpp`](portugal-passaporte-cpp/) | [README](portugal-passaporte-cpp/README.md) | [spec](portugal-passaporte-cpp/spec/index.md) |
| C# | [`portugal-passaporte-csharp`](portugal-passaporte-csharp/) | [README](portugal-passaporte-csharp/README.md) | [spec](portugal-passaporte-csharp/spec/index.md) |
| Elixir | [`portugal-passaporte-elixir`](portugal-passaporte-elixir/) | [README](portugal-passaporte-elixir/README.md) | [spec](portugal-passaporte-elixir/spec/index.md) |
| Go | [`portugal-passaporte-go`](portugal-passaporte-go/) | [README](portugal-passaporte-go/README.md) | [spec](portugal-passaporte-go/spec/index.md) |
| Java | [`portugal-passaporte-java`](portugal-passaporte-java/) | [README](portugal-passaporte-java/README.md) | [spec](portugal-passaporte-java/spec/index.md) |
| JavaScript | [`portugal-passaporte-javascript`](portugal-passaporte-javascript/) | [README](portugal-passaporte-javascript/README.md) | [spec](portugal-passaporte-javascript/spec/index.md) |
| Kotlin | [`portugal-passaporte-kotlin`](portugal-passaporte-kotlin/) | [README](portugal-passaporte-kotlin/README.md) | [spec](portugal-passaporte-kotlin/spec/index.md) |
| PHP | [`portugal-passaporte-php`](portugal-passaporte-php/) | [README](portugal-passaporte-php/README.md) | [spec](portugal-passaporte-php/spec/index.md) |
| Python | [`portugal-passaporte-python`](portugal-passaporte-python/) | [README](portugal-passaporte-python/README.md) | [spec](portugal-passaporte-python/spec/index.md) |
| Ruby | [`portugal-passaporte-ruby`](portugal-passaporte-ruby/) | [README](portugal-passaporte-ruby/README.md) | [spec](portugal-passaporte-ruby/spec/index.md) |
| Rust | [`portugal-passaporte-rust`](portugal-passaporte-rust/) | [README](portugal-passaporte-rust/README.md) | [spec](portugal-passaporte-rust/spec/index.md) |
| Swift | [`portugal-passaporte-swift`](portugal-passaporte-swift/) | [README](portugal-passaporte-swift/README.md) | [spec](portugal-passaporte-swift/spec/index.md) |
| TypeScript | [`portugal-passaporte-typescript`](portugal-passaporte-typescript/) | [README](portugal-passaporte-typescript/README.md) | [spec](portugal-passaporte-typescript/spec/index.md) |
| Zig | [`portugal-passaporte-zig`](portugal-passaporte-zig/) | [README](portugal-passaporte-zig/README.md) | [spec](portugal-passaporte-zig/spec/index.md) |

## Privacy and security

A national identifier is personal data. Validate it at the point of entry, store it only where
needed, and keep it out of logs, URLs, analytics, and error messages. None of these packages log,
store, or transmit input, and their errors carry no part of the rejected value.

## License

MIT, Apache-2.0, BSD-3-Clause, GPL-2.0-only, GPL-3.0-only, OGL-UK-3.0, CC-BY-SA-4.0; see [LICENSE.md](../LICENSE.md).
