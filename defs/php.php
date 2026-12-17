// ==== portugal-passaporte
private static function validateCompact(string $s): ?ErrorKind
{
    // Format only: one letter then six digits. No check digit is applied because none is
    // published.
    return self::lettersThenDigits($s, 1, 6);
}

/**
 * Checks that $s is exactly $letters upper-case letters followed by $digits digits: a
 * non-alphanumeric or lower-case character is Characters, the wrong total length is Length,
 * and letters and digits in the wrong places are Structure.
 */
private static function lettersThenDigits(string $s, int $letters, int $digits): ?ErrorKind
{
    // Reject anything outside digits and upper-case letters first.
    if (!self::isUpperAlnum($s)) {
        return ErrorKind::Characters;
    }
    // The total length is fixed by the layout.
    if (strlen($s) !== $letters + $digits) {
        return ErrorKind::Length;
    }
    // The prefix must be all letters and the rest all digits.
    return self::isUpper(substr($s, 0, $letters)) && self::isDigits(substr($s, $letters)) ? null : ErrorKind::Structure;
}
// TESTS
public function testCoversWorkedCases(): void
{
    $this->expect('C12345', ErrorKind::Length);
    $this->expect('0123456', ErrorKind::Structure);
}
