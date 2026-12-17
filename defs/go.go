// ==== portugal-passaporte
func validateCompact(s string) ErrorKind {
	// Format only: one letter then six digits. No check digit is applied because none is
	// published.
	return lettersThenDigits(s, 1, 6)
}

// lettersThenDigits checks that s is exactly `letters` upper-case letters followed by `digits`
// digits: a non-alphanumeric or lower-case character is Characters, the wrong total length is
// Length, and letters and digits in the wrong places are Structure.
func lettersThenDigits(s string, letters, digits int) ErrorKind {
	// Reject anything outside digits and upper-case letters first.
	if !isUpperAlnum(s) {
		return Characters
	}
	// The total length is fixed by the layout.
	if len(s) != letters+digits {
		return Length
	}
	// The prefix must be all letters and the rest all digits.
	if isUpper(s[:letters]) && isDigits(s[letters:]) {
		return none
	}
	return Structure
}
// TESTS
func TestCoversWorkedCases(t *testing.T) {
	expect(t, "C12345", Length)
	expect(t, "0123456", Structure)
}
