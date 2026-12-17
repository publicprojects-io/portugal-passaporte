# ==== portugal-passaporte
def _validate_compact(s: str) -> ErrorKind | None:
    # Format only: one letter then six digits. No check digit is applied because none is
    # published.
    return _letters_then_digits(s, 1, 6)


def _letters_then_digits(s: str, letters: int, digits: int) -> ErrorKind | None:
    """Checks that ``s`` is exactly ``letters`` upper-case letters followed by ``digits``
    digits: a non-alphanumeric or lower-case character is ``CHARACTERS``, the wrong total length
    is ``LENGTH``, and letters and digits in the wrong places are ``STRUCTURE``."""
    # Reject anything outside digits and upper-case letters first.
    if not _is_upper_alnum(s):
        return ErrorKind.CHARACTERS
    # The total length is fixed by the layout.
    if len(s) != letters + digits:
        return ErrorKind.LENGTH
    # The prefix must be all letters and the rest all digits.
    if _is_upper(s[:letters]) and _is_digits(s[letters:]):
        return None
    return ErrorKind.STRUCTURE
# TESTS
def test_covers_worked_cases() -> None:
    expect("C12345", ErrorKind.LENGTH)
    expect("0123456", ErrorKind.STRUCTURE)
