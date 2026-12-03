package io.publicprojects.portugal_passaporte

/**
 * A National Passport Number (Portugal) that has passed validate, held in its compact form; its
 * companion object holds the functions that validate one.
 *
 * Uniform optical-model passport identified by one letter and six digits — position 1 is a letter
 * [A-Z] and positions 2–7 are digits [0-9].
 *
 * One upper-case letter followed by six digits. No check digit is published.
 *
 * Nothing is repaired: a value is never trimmed to length, padded, re-cased or guessed. A value
 * that passes is well formed; it does not prove that the identifier was issued.
 *
 * The constructor is private: the only ways to make a value are [parse] and [parseOrNull], and
 * both validate first, so holding one proves the value is well formed. Equality uses the compact
 * form, so two spellings of the same identifier are equal. This is a plain class rather than a
 * value class so that Java callers see ordinary method names.
 *
 * This package is the Kotlin twin of the Rust crate `portugal-passaporte`: same rules, same error
 * kinds, same worked examples. The contract is in `spec/index.md`.
 *
 * ```kotlin
 * PortugalPassaporte.validate("C123456") // null
 * PortugalPassaporte.parse("C123456").value // "C123456"
 * ```
 *
 * @property value The identifier in its [compact] form.
 */
class PortugalPassaporte private constructor(val value: String) : Comparable<PortugalPassaporte> {
    /** True when both hold the same compact form. */
    override fun equals(other: Any?): Boolean = other is PortugalPassaporte && value == other.value

    override fun hashCode(): Int = value.hashCode()

    /** Orders by the compact form. */
    override fun compareTo(other: PortugalPassaporte): Int = value.compareTo(other.value)

    /** The [compact] form, without separators. */
    override fun toString(): String = value

    companion object {
        /**
         * Validates a National Passport Number (Portugal). The value is first
         * reduced to its [compact] form; the rules then run in order and the first one broken is
         * returned. The errors this identifier can report, in that order:
         *
         * - [ErrorKind.CHARACTERS]: a character outside the identifier's alphabet, such as a letter
         *   where only digits belong, a lower-case letter, or a symbol.
         * - [ErrorKind.LENGTH]: too few or too many characters once separators are removed.
         * - [ErrorKind.STRUCTURE]: a rule of the scheme is broken, such as an unassigned prefix, a
         *   reserved block, a region code that does not exist, or a serial that is never issued.
         *
         * @param value the identifier as typed or stored, with or without separators
         * @return null when every rule passes, otherwise the first rule broken. A passing value is
         *     well formed; it is not proof that the identifier was issued.
         */
        @JvmStatic
        fun validate(value: String): ErrorKind? =
            // Separators are removed first, then the identifier's own rules run on what remains.
            validateCompact(compactUnchecked(value))

        /**
         * True when [validate] accepts the identifier.
         *
         * @param value the identifier as typed or stored
         */
        @JvmStatic
        fun isValid(value: String): Boolean = validate(value) == null

        /**
         * The identifier with its separators (space, dot, dash, slash) removed; nothing else is
         * touched.
         *
         * [validate] calls this first, and [PortugalPassaporte] stores its result. It never fails
         * on a string: validation, not normalization, decides whether a value is acceptable.
         * Applying it twice gives the same result as applying it once.
         *
         * @param value the identifier as typed or stored
         * @return the compact form
         */
        @JvmStatic
        fun compact(value: String): String = compactUnchecked(value)

        /**
         * Validates the identifier and keeps its [compact] form.
         *
         * @param value the identifier as typed or stored
         * @return the validated identifier
         * @throws IdentifierException naming the first rule broken
         */
        @JvmStatic
        fun parse(value: String): PortugalPassaporte {
            validate(value)?.let { throw IdentifierException(it) }
            return PortugalPassaporte(compactUnchecked(value))
        }

        /**
         * Like [parse], but returns null instead of throwing for an invalid value.
         *
         * @param value the identifier as typed or stored
         * @return the validated identifier, or null
         */
        @JvmStatic
        fun parseOrNull(value: String): PortugalPassaporte? = if (isValid(value)) PortugalPassaporte(compactUnchecked(value)) else null

        // -------------------------------------------------------------------------------------
        // The validator. It receives the compact form and applies the scheme's rules in order,
        // returning the first rule broken, or null when every rule passes. It returns exactly
        // what the Rust crate's validator returns for the same input.

        private fun validateCompact(s: String): ErrorKind? {
            // Format only: one letter then six digits. No check digit is applied because none is
            // published.
            return lettersThenDigits(s, 1, 6)
        }
        /**
         * Checks that [s] is exactly [letters] upper-case letters followed by [digits] digits: a
         * non-alphanumeric or lower-case character is CHARACTERS, the wrong total length is LENGTH, and
         * letters and digits in the wrong places are STRUCTURE.
         */
        private fun lettersThenDigits(s: String, letters: Int, digits: Int): ErrorKind? {
            // Reject anything outside digits and upper-case letters first.
            if (!isUpperAlnum(s)) {
                return ErrorKind.CHARACTERS
            }
            // The total length is fixed by the layout.
            if (s.length != letters + digits) {
                return ErrorKind.LENGTH
            }
            // The prefix must be all letters and the rest all digits.
            return if (isUpper(s.substring(0, letters)) && isDigits(s.substring(letters))) null else ErrorKind.STRUCTURE
        }

        /** Separators removed; see [compact]. */
        private fun compactUnchecked(value: String): String = stripSeparators(value)
    }
}

// ---------------------------------------------------------------------------------------------
// Private helpers. Each identifier package carries its own copy of the helpers it uses, so the
// packages share no code and have no dependencies beyond the Kotlin standard library.

/** The identifier with its separators (space, dot, dash, slash) removed; nothing else is touched. */
private fun stripSeparators(value: String): String =
    value.filter { it != ' ' && it != '.' && it != '-' && it != '/' }

/** True when [s] is non-empty and every character is an ASCII digit. */
private fun isDigits(s: String): Boolean = s.isNotEmpty() && s.all { it in '0'..'9' }

/** True when [s] is non-empty and every character is an ASCII upper-case letter. */
private fun isUpper(s: String): Boolean = s.isNotEmpty() && s.all { it in 'A'..'Z' }

/** True when [s] is non-empty and every character is an ASCII digit or upper-case letter. */
private fun isUpperAlnum(s: String): Boolean =
    s.isNotEmpty() && s.all { it in '0'..'9' || it in 'A'..'Z' }
