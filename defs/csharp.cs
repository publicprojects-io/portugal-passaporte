// ==== portugal-passaporte
private static E? ValidateCompact(string s)
{
    // Format only: one letter then six digits. No check digit is applied because none is
    // published.
    return LettersThenDigits(s, 1, 6);
}
/// <summary>
/// Checks that <paramref name="s"/> is exactly <paramref name="letters"/> upper-case letters
/// followed by <paramref name="digits"/> digits: a non-alphanumeric or lower-case character is
/// <c>Characters</c>, the wrong total length is <c>Length</c>, and letters and digits in the
/// wrong places are <c>Structure</c>.
/// </summary>
private static E? LettersThenDigits(string s, int letters, int digits)
{
    // Reject anything outside digits and upper-case letters first.
    if (!IsUpperAlnum(s))
    {
        return E.Characters;
    }
    // The total length is fixed by the layout.
    if (s.Length != letters + digits)
    {
        return E.Length;
    }
    // The prefix must be all letters and the rest all digits.
    return IsUpper(s[..letters]) && IsDigits(s[letters..]) ? null : E.Structure;
}
// TESTS
/// <summary>Covers worked cases.</summary>
[Fact]
public void CoversWorkedCases()
{
    Assert.Equal(E.Length, Id.Validate("C12345"));
    Assert.Equal(E.Structure, Id.Validate("0123456"));
}
