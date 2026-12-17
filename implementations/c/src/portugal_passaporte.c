/*
 * portugal_passaporte.c: the National Passport Number (Portugal) validator.
 *
 * The C twin of the Rust crate portugal-passaporte; the public API is documented in
 * include/portugal_passaporte.h and
 * the contract in spec/index.md. Every helper here is static: the only visible symbols are the
 * portugal_passaporte_ functions declared in the header.
 */
#include "portugal_passaporte.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* The size of the stack buffer validation compacts into. A longer compact form (far longer
 * than any identifier) is built on the heap, so that the answer is the Rust crate's for every
 * input, however long. */
#define COMPACT_STACK_BUFFER 256

/* ---------------------------------------------------------------------------------------------
 * Private helpers. Each identifier library carries its own copy of the helpers it uses, so the
 * libraries share no code and have no dependencies. */

/* Writes byte c at position at of a compact form being built in out (out_size bytes), when it
 * fits with room left for the terminating NUL; otherwise does nothing. Every compact function
 * writes through emit, so a short buffer is never overrun, and returns the full length. */
static void emit(char *out, size_t out_size, size_t at, char c) {
    if (out != NULL && at + 1 < out_size) {
        out[at] = c;
    }
}

/* The identifier (length bytes) with its separators (space, dot, dash, slash) removed; nothing
 * else is touched. Writes what fits into out (see emit) and returns the full length. */
static size_t strip_separators(const char *value, size_t length, char *out, size_t out_size) {
    size_t len = 0;
    for (size_t i = 0; i < length; i++) {
        char c = value[i];
        if (c != ' ' && c != '.' && c != '-' && c != '/') {
            emit(out, out_size, len++, c);
        }
    }
    return len;
}

/* True when byte c is an ASCII digit. */
static bool is_digit(char c) {
    return c >= '0' && c <= '9';
}

/* True when byte c is an ASCII upper-case letter. */
static bool is_upper_letter(char c) {
    return c >= 'A' && c <= 'Z';
}

/* True when s (n bytes) is non-empty and every byte is an ASCII digit. */
static bool is_digits(const char *s, size_t n) {
    if (n == 0) {
        return false;
    }
    for (size_t i = 0; i < n; i++) {
        if (!is_digit(s[i])) {
            return false;
        }
    }
    return true;
}

/* True when s (n bytes) is non-empty and every byte is an ASCII upper-case letter. */
static bool is_upper(const char *s, size_t n) {
    if (n == 0) {
        return false;
    }
    for (size_t i = 0; i < n; i++) {
        if (!is_upper_letter(s[i])) {
            return false;
        }
    }
    return true;
}

/* True when s (n bytes) is non-empty and every byte is an ASCII digit or upper-case letter. */
static bool is_upper_alnum(const char *s, size_t n) {
    if (n == 0) {
        return false;
    }
    for (size_t i = 0; i < n; i++) {
        if (!is_digit(s[i]) && !is_upper_letter(s[i])) {
            return false;
        }
    }
    return true;
}

/* ---------------------------------------------------------------------------------------------
 * The compact form, built into a caller's buffer. */

static size_t compact_unchecked(const char *value, size_t length, char *out, size_t out_size);

/* The compact form of value (length bytes) as a NUL-terminated string of *len bytes: in buf
 * (buf_size bytes) when it fits, otherwise in a new heap block that the caller frees. NULL only
 * when that heap allocation fails. */
static char *compact_view(const char *value, size_t length, char *buf, size_t buf_size, size_t *len) {
    size_t n = compact_unchecked(value, length, buf, buf_size);
    *len = n;
    if (n < buf_size) {
        buf[n] = '\0';
        return buf;
    }
    char *heap = malloc(n + 1);
    if (heap == NULL) {
        return NULL;
    }
    (void)compact_unchecked(value, length, heap, n + 1);
    heap[n] = '\0';
    return heap;
}

/* ---------------------------------------------------------------------------------------------
 * The validator. It receives the compact form (s, n bytes; s[n] is NUL) and applies the
 * scheme's rules in order, returning the first rule broken, or PORTUGAL_PASSAPORTE_OK when every
 * rule passes. It
 * returns exactly what the Rust crate's validator returns for the same input. */

/* Checks that s is exactly letters upper-case letters followed by digits digits:
 * a non-alphanumeric or lower-case character is Characters, the wrong total length is
 * Length, and letters and digits in the wrong places are Structure. */
static portugal_passaporte_result letters_then_digits(const char *s, size_t n, size_t letters, size_t digits) {
    // Reject anything outside digits and upper-case letters first.
    if (!is_upper_alnum(s, n)) {
        return PORTUGAL_PASSAPORTE_CHARACTERS;
    }
    // The total length is fixed by the layout.
    if (n != letters + digits) {
        return PORTUGAL_PASSAPORTE_LENGTH;
    }
    // The prefix must be all letters and the rest all digits.
    if (is_upper(s, letters) && is_digits(s + letters, n - letters)) {
        return PORTUGAL_PASSAPORTE_OK;
    }
    return PORTUGAL_PASSAPORTE_STRUCTURE;
}
static portugal_passaporte_result validate_compact(const char *s, size_t n) {
    // Format only: one letter then six digits. No check digit is applied because none is
    // published.
    return letters_then_digits(s, n, 1, 6);
}

/* Removes separators; see the public compact function. */
static size_t compact_unchecked(const char *value, size_t length, char *out, size_t out_size) {
    return strip_separators(value, length, out, out_size);
}

/* ---------------------------------------------------------------------------------------------
 * The public API. */

portugal_passaporte_result portugal_passaporte_validate(const char *value) {
    if (value == NULL) {
        return PORTUGAL_PASSAPORTE_CHARACTERS;
    }
    return portugal_passaporte_validate_n(value, strlen(value));
}

portugal_passaporte_result portugal_passaporte_validate_n(const char *value, size_t length) {
    if (value == NULL) {
        return PORTUGAL_PASSAPORTE_CHARACTERS;
    }
    /* Separators are removed first, then the identifier's own rules run on what remains. */
    char buf[COMPACT_STACK_BUFFER];
    size_t n;
    char *s = compact_view(value, length, buf, sizeof buf, &n);
    if (s == NULL) {
        /* Only a compact form of COMPACT_STACK_BUFFER bytes or more reaches the heap, and no
         * identifier is that long. */
        return PORTUGAL_PASSAPORTE_LENGTH;
    }
    portugal_passaporte_result result = validate_compact(s, n);
    if (s != buf) {
        free(s);
    }
    return result;
}

bool portugal_passaporte_is_valid(const char *value) {
    return portugal_passaporte_validate(value) == PORTUGAL_PASSAPORTE_OK;
}

bool portugal_passaporte_is_valid_n(const char *value, size_t length) {
    return portugal_passaporte_validate_n(value, length) == PORTUGAL_PASSAPORTE_OK;
}

size_t portugal_passaporte_compact(const char *value, char *out, size_t out_size) {
    return portugal_passaporte_compact_n(value, value == NULL ? 0 : strlen(value), out, out_size);
}

size_t portugal_passaporte_compact_n(const char *value, size_t length, char *out, size_t out_size) {
    if (out == NULL) {
        out_size = 0;
    }
    size_t n = value == NULL ? 0 : compact_unchecked(value, length, out, out_size);
    if (out_size > 0) {
        out[n < out_size ? n : out_size - 1] = '\0';
    }
    return n;
}

portugal_passaporte_result portugal_passaporte_parse(const char *value, portugal_passaporte_value *out) {
    if (out == NULL) {
        return PORTUGAL_PASSAPORTE_CHARACTERS;
    }
    out->compact[0] = '\0';
    portugal_passaporte_result result = portugal_passaporte_validate(value);
    if (result != PORTUGAL_PASSAPORTE_OK) {
        return result;
    }
    if (portugal_passaporte_compact(value, out->compact, sizeof out->compact) >= sizeof out->compact) {
        /* Unreachable: no valid compact form is that long. */
        out->compact[0] = '\0';
        return PORTUGAL_PASSAPORTE_LENGTH;
    }
    return PORTUGAL_PASSAPORTE_OK;
}

const char *portugal_passaporte_describe(portugal_passaporte_result result) {
    switch (result) {
    case PORTUGAL_PASSAPORTE_OK:
        return "valid";
    case PORTUGAL_PASSAPORTE_CHARACTERS:
        return "characters that cannot appear in this identifier";
    case PORTUGAL_PASSAPORTE_LENGTH:
        return "the wrong number of characters";
    case PORTUGAL_PASSAPORTE_CHECKSUM:
        return "the check digit or check letter does not match";
    case PORTUGAL_PASSAPORTE_DATE:
        return "an embedded date that is not a real calendar date";
    case PORTUGAL_PASSAPORTE_STRUCTURE:
        return "a structural rule of the scheme is broken";
    }
    return "unknown result";
}
