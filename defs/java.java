// ==== portugal-passaporte
private static ErrorKind validateCompact(String s) {
    // Format only: one letter then six digits. No check digit is applied because none is
    // published.
    return lettersThenDigits(s, 1, 6);
}
/**
 * Checks that {@code s} is exactly {@code letters} upper-case letters followed by {@code digits}
 * digits: a non-alphanumeric or lower-case character is {@code CHARACTERS}, the wrong total
 * length is {@code LENGTH}, and letters and digits in the wrong places are {@code STRUCTURE}.
 */
private static ErrorKind lettersThenDigits(String s, int letters, int digits) {
    // Reject anything outside digits and upper-case letters first.
    if (!isUpperAlnum(s)) {
        return ErrorKind.CHARACTERS;
    }
    // The total length is fixed by the layout.
    if (s.length() != letters + digits) {
        return ErrorKind.LENGTH;
    }
    // The prefix must be all letters and the rest all digits.
    return isUpper(s.substring(0, letters)) && isDigits(s.substring(letters)) ? null : ErrorKind.STRUCTURE;
}
// TESTS
@Test
void coversWorkedCases() {
    expect("C12345", ErrorKind.LENGTH);
    expect("0123456", ErrorKind.STRUCTURE);
}
