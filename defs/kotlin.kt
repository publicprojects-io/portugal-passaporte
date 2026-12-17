// ==== portugal-passaporte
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
// TESTS
@Test
fun coversWorkedCases() {
    expect("C12345", ErrorKind.LENGTH)
    expect("0123456", ErrorKind.STRUCTURE)
}
