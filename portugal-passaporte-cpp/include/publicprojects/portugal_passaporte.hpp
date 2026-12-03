/// @file
/// @brief Validate the National Passport Number of Portugal (Passaporte).
///
/// Uniform optical-model passport identified by one letter and six digits — position 1 is a letter
/// [A-Z] and positions 2–7 are digits [0-9].
///
/// One upper-case letter followed by six digits. No check digit is published.
///
/// The rules are tried in order and the first one broken is reported:
///
///  - error_kind::characters: a character outside the identifier's alphabet, such as a letter where
///    only digits belong, a lower-case letter, or a symbol.
///  - error_kind::length: too few or too many characters once separators are removed.
///  - error_kind::structure: a rule of the scheme is broken, such as an unassigned prefix, a
///    reserved block, a region code that does not exist, or a serial that is never issued.
///
/// Nothing is repaired: a value is never trimmed to length, padded, re-cased or guessed. A value
/// that passes is well formed; it does not prove that the identifier was issued.
///
/// This header is the C++ twin of the Rust crate portugal-passaporte: same rules, same error kinds,
/// same worked examples. The contract is in spec/index.md. It needs C++17 and nothing beyond the
/// standard library.
///
/// @code
/// namespace id = publicprojects::portugal_passaporte;
/// id::validate("C123456");                    // std::nullopt
/// id::identifier::parse("C123456").value();   // "C123456"
/// @endcode

#ifndef PUBLICPROJECTS_PORTUGAL_PASSAPORTE_HPP
#define PUBLICPROJECTS_PORTUGAL_PASSAPORTE_HPP

#include <cstddef>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

/// @brief Validators for national identifiers; each identifier has its own nested namespace.
namespace publicprojects {

/// @brief The National Passport Number (Portugal): validate, compact and parse.
namespace portugal_passaporte {

/// @brief Why an identifier failed validation: which rule it broke.
///
/// The kinds are the same in every identifier library of this family, and match the Rust
/// crates' Error variants. Neither a kind nor its description contains any part of the input,
/// so both are safe to log.
enum class error_kind {
    /// Characters: Characters that cannot appear in this identifier. For this identifier: a
    /// character outside the identifier's alphabet, such as a letter where only digits belong, a
    /// lower-case letter, or a symbol.
    characters,

    /// Length: The wrong number of characters. For this identifier: too few or too many characters
    /// once separators are removed.
    length,

    /// Checksum: The check digit or check letter does not match. Never reported by this identifier;
    /// it exists so that every identifier package has the same error kinds.
    checksum,

    /// Date: An embedded date of birth that is not a real calendar date. Never reported by this
    /// identifier; it exists so that every identifier package has the same error kinds.
    date,

    /// Structure: Another structural rule of the scheme (an unassigned prefix, a reserved block, an
    /// impossible serial). For this identifier: a rule of the scheme is broken, such as an
    /// unassigned prefix, a reserved block, a region code that does not exist, or a serial that is
    /// never issued.
    structure,
};

/// @brief A short lower-case description of the rule, the same text as the Rust crate's Display.
///
/// @param kind the rule broken
/// @return the fixed description, such as "the check digit or check letter does not match"; it
///     never contains any part of the input
[[nodiscard]] constexpr std::string_view describe(error_kind kind) noexcept {
    switch (kind) {
    case error_kind::characters:
        return "characters that cannot appear in this identifier";
    case error_kind::length:
        return "the wrong number of characters";
    case error_kind::checksum:
        return "the check digit or check letter does not match";
    case error_kind::date:
        return "an embedded date that is not a real calendar date";
    case error_kind::structure:
        return "a structural rule of the scheme is broken";
    }
    return "unknown error kind";
}

/// @brief Thrown by identifier::parse for a value that validate rejects.
///
/// kind() names the rule broken and what() is that rule's describe text; neither contains any
/// part of the input, so the exception is safe to log.
class identifier_error : public std::invalid_argument {
public:
    /// @brief Makes the exception for one rule.
    /// @param rule the rule the value broke
    explicit identifier_error(error_kind rule)
        : std::invalid_argument(std::string(describe(rule))), kind_(rule) {}

    /// @brief The rule the value broke.
    /// @return the error kind
    [[nodiscard]] error_kind kind() const noexcept { return kind_; }

private:
    error_kind kind_;
};

/// @brief Implementation details: the validator and the helpers it uses. Not part of the API.
///
/// The validator receives the compact form and applies the scheme's rules in order, returning
/// the first rule broken, or std::nullopt when every rule passes. It returns exactly what the
/// Rust crate's validator returns for the same input. Each identifier library carries its own
/// copy of the helpers it uses, so the libraries share no code and have no dependencies.
namespace detail {

/// True when the byte `c` is an ASCII digit.
inline bool is_ascii_digit(char c) noexcept {
    return c >= '0' && c <= '9';
}

/// True when the byte `c` is an ASCII upper-case letter.
inline bool is_ascii_upper(char c) noexcept {
    return c >= 'A' && c <= 'Z';
}

/// The identifier with its separators (space, dot, dash, slash) removed; nothing else is touched.
inline std::string strip_separators(std::string_view value) {
    std::string out;
    out.reserve(value.size());
    for (char c : value) {
        if (c != ' ' && c != '.' && c != '-' && c != '/') {
            out.push_back(c);
        }
    }
    return out;
}

/// True when `s` is non-empty and every byte is an ASCII digit.
inline bool is_digits(std::string_view s) noexcept {
    if (s.empty()) {
        return false;
    }
    for (char c : s) {
        if (!is_ascii_digit(c)) {
            return false;
        }
    }
    return true;
}

/// True when `s` is non-empty and every byte is an ASCII upper-case letter.
inline bool is_upper(std::string_view s) noexcept {
    if (s.empty()) {
        return false;
    }
    for (char c : s) {
        if (!is_ascii_upper(c)) {
            return false;
        }
    }
    return true;
}

/// True when `s` is non-empty and every byte is an ASCII digit or upper-case letter.
inline bool is_upper_alnum(std::string_view s) noexcept {
    if (s.empty()) {
        return false;
    }
    for (char c : s) {
        if (!is_ascii_digit(c) && !is_ascii_upper(c)) {
            return false;
        }
    }
    return true;
}

/// Checks that `s` is exactly `letters` upper-case letters followed by `digits` digits: a
/// non-alphanumeric or lower-case character is Characters, the wrong total length is Length,
/// and letters and digits in the wrong places are Structure.
inline std::optional<error_kind> letters_then_digits(std::string_view s, std::size_t letters, std::size_t digits) {
    // Reject anything outside digits and upper-case letters first.
    if (!is_upper_alnum(s)) {
        return error_kind::characters;
    }
    // The total length is fixed by the layout.
    if (s.size() != letters + digits) {
        return error_kind::length;
    }
    // The prefix must be all letters and the rest all digits.
    if (is_upper(s.substr(0, letters)) && is_digits(s.substr(letters))) {
        return std::nullopt;
    }
    return error_kind::structure;
}

inline std::optional<error_kind> validate_compact(std::string_view s) {
    // Format only: one letter then six digits. No check digit is applied because none is
    // published.
    return letters_then_digits(s, 1, 6);
}

/// Separators removed; see publicprojects::portugal_passaporte::compact.
inline std::string compact_unchecked(std::string_view value) {
    return strip_separators(value);
}

}  // namespace detail

/// @brief Validates a National Passport Number (Portugal).
///
/// The value is first reduced to its compact() form; the rules then run in order and the first
/// one broken is returned. The errors this identifier can report, in that order:
///
///  - error_kind::characters: a character outside the identifier's alphabet, such as a letter where
///    only digits belong, a lower-case letter, or a symbol.
///  - error_kind::length: too few or too many characters once separators are removed.
///  - error_kind::structure: a rule of the scheme is broken, such as an unassigned prefix, a
///    reserved block, a region code that does not exist, or a serial that is never issued.
///
/// @param value the identifier as typed or stored, with or without separators; read as bytes
/// @return std::nullopt when every rule passes, otherwise the first rule broken. A passing
///     value is well formed; it is not proof that the identifier was issued.
[[nodiscard]] inline std::optional<error_kind> validate(std::string_view value) {
    // Separators are removed first, then the identifier's own rules run on what remains.
    return detail::validate_compact(detail::compact_unchecked(value));
}

/// @brief True when validate() accepts the identifier.
/// @param value the identifier as typed or stored
/// @return whether the identifier is well formed
[[nodiscard]] inline bool is_valid(std::string_view value) {
    return !validate(value).has_value();
}

/// @brief The identifier with its separators (space, dot, dash, slash) removed; nothing else is
/// touched.
///
/// validate() calls this first, and identifier stores its result. It never fails on a string:
/// validation, not normalization, decides whether a value is acceptable. Applying it twice gives
/// the same result as applying it once.
///
/// @param value the identifier as typed or stored
/// @return the compact form
[[nodiscard]] inline std::string compact(std::string_view value) {
    return detail::compact_unchecked(value);
}

/// @brief A National Passport Number (Portugal) that has passed validate(), held in its compact()
/// form.
///
/// The constructor is private: the only ways to make a value are parse() and try_parse(), and
/// both validate first, so holding one proves the value is well formed (a moved-from value is
/// empty). Comparison uses the compact form, so two spellings of one identifier are equal.
class identifier {
public:
    /// @brief Validates the identifier and keeps its compact() form.
    /// @param value the identifier as typed or stored
    /// @return the validated identifier
    /// @throws identifier_error naming the first rule broken
    static identifier parse(std::string_view value) {
        if (const auto error = validate(value)) {
            throw identifier_error(*error);
        }
        return identifier(detail::compact_unchecked(value));
    }

    /// @brief Like parse(), but returns std::nullopt instead of throwing for an invalid value.
    /// @param value the identifier as typed or stored
    /// @return the validated identifier, or std::nullopt
    [[nodiscard]] static std::optional<identifier> try_parse(std::string_view value) {
        if (!is_valid(value)) {
            return std::nullopt;
        }
        return identifier(detail::compact_unchecked(value));
    }

    /// @brief The identifier in its compact() form.
    /// @return the compact form
    [[nodiscard]] const std::string& value() const noexcept { return value_; }

    /// @brief Equal when both hold the same compact form.
    friend bool operator==(const identifier& a, const identifier& b) noexcept { return a.value_ == b.value_; }
    /// @brief Not equal when the compact forms differ.
    friend bool operator!=(const identifier& a, const identifier& b) noexcept { return a.value_ != b.value_; }
    /// @brief Orders by the compact form.
    friend bool operator<(const identifier& a, const identifier& b) noexcept { return a.value_ < b.value_; }
    /// @brief Orders by the compact form.
    friend bool operator<=(const identifier& a, const identifier& b) noexcept { return a.value_ <= b.value_; }
    /// @brief Orders by the compact form.
    friend bool operator>(const identifier& a, const identifier& b) noexcept { return a.value_ > b.value_; }
    /// @brief Orders by the compact form.
    friend bool operator>=(const identifier& a, const identifier& b) noexcept { return a.value_ >= b.value_; }

private:
    explicit identifier(std::string compact_value) : value_(std::move(compact_value)) {}

    std::string value_;
};

}  // namespace portugal_passaporte
}  // namespace publicprojects

namespace std {

/// @brief Hashes an identifier by its compact form, so it can key an unordered container.
template <>
struct hash<publicprojects::portugal_passaporte::identifier> {
    /// @brief The hash of the compact form.
    /// @param id the identifier
    /// @return the hash
    std::size_t operator()(const publicprojects::portugal_passaporte::identifier& id) const noexcept {
        return std::hash<std::string>{}(id.value());
    }
};

}  // namespace std

#endif  // PUBLICPROJECTS_PORTUGAL_PASSAPORTE_HPP
