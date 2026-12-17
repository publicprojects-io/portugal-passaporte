# ==== portugal-passaporte
def validate_compact(s)
  # Format only: one letter then six digits. No check digit is applied because none is
  # published.
  letters_then_digits(s, 1, 6)
end

# Checks that +s+ is exactly +letters+ upper-case letters followed by +digits+ digits: a
# non-alphanumeric or lower-case character is +:characters+, the wrong total length is
# +:length+, and letters and digits in the wrong places are +:structure+.
#
# @param s [String]
# @param letters [Integer]
# @param digits [Integer]
# @return [Symbol, nil]
def letters_then_digits(s, letters, digits)
  # Reject anything outside digits and upper-case letters first.
  return :characters unless is_upper_alnum(s)
  # The total length is fixed by the layout.
  return :length if s.length != letters + digits

  # The prefix must be all letters and the rest all digits.
  is_upper(s[0...letters]) && is_digits(s[letters..]) ? nil : :structure
end
# TESTS
def test_covers_worked_cases
  assert_kind "C12345", :length
  assert_kind "0123456", :structure
end
