// ==== portugal-passaporte
// EXAMPLE: "C123456"
/// One upper-case letter followed by six digits. No check digit is published.
fn validate_compact(s: &str) -> Result<(), E> {
    // Format only: one letter then six digits. No check digit is applied because none is
    // published.
    letters_then_digits(s, 1, 6)
}
/// Checks that `s` is exactly `letters` upper-case letters followed by `digits` digits:
/// a non-alphanumeric or lower-case character is `Characters`, the wrong total length is
/// `Length`, and letters and digits in the wrong places are `Structure`.
fn letters_then_digits(s: &str, letters: usize, digits: usize) -> Result<(), E> {
    // Reject anything outside digits and upper-case letters first.
    if !is_upper_alnum(s) {
        return Err(E::Characters);
    }
    // The total length is fixed by the layout.
    if s.len() != letters + digits {
        return Err(E::Length);
    }
    // The prefix must be all letters and the rest all digits.
    if is_upper(&s[..letters]) && is_digits(&s[letters..]) { Ok(()) } else { Err(E::Structure) }
}
// TESTS
#[test]
fn covers_worked_cases() {
    assert_eq!(validate("C12345"), Err(E::Length));
    assert_eq!(validate("0123456"), Err(E::Structure));
}
