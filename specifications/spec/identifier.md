---
title: "Identifier: National Passport Number (Portugal)"
identifier: portugal-passaporte
version: 0.1.0
status: accepted
---

# Identifier: National Passport Number (Portugal)

| | |
|---|---|
| Country | Portugal |
| Country (native) | Portugal |
| ISO 3166 code | `PT` |
| Identifier | National Passport Number |
| Native name | Passaporte |
| Check digit | none published; format rules only |
| Error kinds reported | `Characters`, `Length`, `Structure` |

## Description

Uniform optical-model passport identified by one letter and six digits — position 1 is a letter [A-Z] and positions 2–7 are digits [0-9].

## Where it is found

Portuguese passport, printed on the data page and in the machine-readable zone.

## Validation is not verification

A value that passes `validate` is well formed. Only the issuing authority can say whether it was
issued, whether it is current, and to whom it belongs.

## References

- [Portuguese passport](https://en.wikipedia.org/wiki/Portuguese_passport)
- Lily Design System `portugal-passaporte-input` and `portugal-passaporte-view` components, whose documented format
  and validator the family follows.
- The reference implementation, the Rust crate [`portugal-passaporte`](https://github.com/publicprojects-io/portugal-passaporte/tree/main/implementations/rust).
