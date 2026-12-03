/**
 * # National Passport Number — Portugal
 *
 * Validate the National Passport Number of Portugal (Passaporte).
 *
 * Uniform optical-model passport identified by one letter and six digits — position 1 is a letter
 * [A-Z] and positions 2–7 are digits [0-9].
 *
 * **Where to find it:** Portuguese passport, printed on the data page and in the machine-readable
 * zone.
 *
 * | | |
 * |---|---|
 * | Country | Portugal (Portugal), ISO 3166 code `PT` |
 * | Identifier | National Passport Number |
 * | Native name | Passaporte |
 * | Check digit | none published; format rules only |
 *
 * ## Format
 *
 * 1 letter [A-Z] and 6 digits [0-9].
 *
 * ## Validation rules
 *
 * One upper-case letter followed by six digits. No check digit is published.
 *
 * The rules are tried in order and the first one broken is reported:
 *
 * - `"Characters"`: a character outside the identifier's alphabet, such as a letter where only digits belong, a lower-case letter, or a symbol.
 * - `"Length"`: too few or too many characters once separators are removed.
 * - `"Structure"`: a rule of the scheme is broken, such as an unassigned prefix, a reserved block, a region code that does not exist, or a serial that is never issued.
 *
 * Nothing is repaired: a value is never trimmed to length, padded, re-cased or guessed. A value
 * that passes is well formed; it does not prove that the identifier was issued.
 *
 * ## Example
 *
 * ```js
 * import { validate, PortugalPassaporte } from "@publicprojects/portugal-passaporte-with-javascript";
 *
 * validate("C123456"); // { valid: true }
 * PortugalPassaporte.parse("C123456").value; // "C123456"
 * ```
 *
 * This package is the JavaScript twin of the Rust crate `portugal-passaporte`: same rules, same
 * error
 * kinds, same worked examples. The contract is in `spec/index.md`.
 *
 * @packageDocumentation
 */

/**
 * The rule an identifier broke. The kinds are the same in every identifier package of this
 * family, and match the Rust crates' `Error` variants.
 */
export type ErrorKind = "Characters" | "Length" | "Checksum" | "Date" | "Structure";

/** The result of {@link validate}: valid, or invalid with the first rule broken. */
export type ValidationResult =
    | { readonly valid: true }
    | { readonly valid: false; readonly error: ErrorKind };

/**
 * A short lower-case description of each {@link ErrorKind}, the same text as the Rust crate's
 * `Display`. It never contains any part of the input.
 */
export declare const ERROR_MESSAGES: {
    readonly Characters: "characters that cannot appear in this identifier";
    readonly Length: "the wrong number of characters";
    readonly Checksum: "the check digit or check letter does not match";
    readonly Date: "an embedded date that is not a real calendar date";
    readonly Structure: "a structural rule of the scheme is broken";
};

/**
 * Thrown by {@link PortugalPassaporte.parse} for a value that {@link validate} rejects. Its `kind` names
 * the rule broken and its `message` is {@link ERROR_MESSAGES}`[kind]`; neither contains any
 * part of the input, so it is safe to log.
 */
export declare class IdentifierError extends Error {
    /** The rule the value broke. */
    readonly kind: ErrorKind;
    /** @param kind - The rule the value broke. */
    constructor(kind: ErrorKind);
}

/**
 * Validates a National Passport Number (Portugal): `{ valid: true }`, or
 * `{ valid: false, error }` naming the first rule broken.
 *
 * @param value - The identifier as typed or stored, with or without separators.
 * @throws TypeError when `value` is not a string.
 *
 * @example
 * ```ts
 * validate("C123456"); // { valid: true }
 * validate("§123456"); // { valid: false, error: "Characters" }
 * ```
 */
export declare function validate(value: string): ValidationResult;

/**
 * True when {@link validate} accepts the identifier.
 *
 * @param value - The identifier as typed or stored.
 * @throws TypeError when `value` is not a string.
 */
export declare function isValid(value: string): boolean;

/**
 * The identifier with its separators (space, dot, dash, slash) removed; nothing else is touched.
 *
 * @param value - The identifier as typed or stored.
 * @throws TypeError when `value` is not a string.
 *
 * @example
 * ```ts
 * compact("C123456"); // "C123456"
 * ```
 */
export declare function compact(value: string): string;

/**
 * A National Passport Number (Portugal) that has passed {@link validate}, held in its
 * {@link compact} form. Make one with {@link PortugalPassaporte.parse} or {@link PortugalPassaporte.tryParse}.
 */
export declare class PortugalPassaporte {
    #private;
    private constructor();
    /**
     * Validates the identifier and keeps its {@link compact} form.
     *
     * @throws {@link IdentifierError} naming the first rule broken.
     * @throws TypeError when `value` is not a string.
     */
    static parse(value: string): PortugalPassaporte;
    /**
     * Like {@link PortugalPassaporte.parse}, but returns `undefined` instead of throwing for an
     * invalid value.
     *
     * @throws TypeError when `value` is not a string.
     */
    static tryParse(value: string): PortugalPassaporte | undefined;
    /** The identifier in its {@link compact} form. */
    get value(): string;
    /** True when both hold the same identifier (compared in {@link compact} form). */
    equals(other: unknown): boolean;
    /** The {@link compact} form, without separators. */
    toString(): string;
    /** The {@link compact} form, so `JSON.stringify` writes the identifier as a string. */
    toJSON(): string;
}
