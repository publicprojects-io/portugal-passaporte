## Steps

The input `s` is the compact form of the value (see [Normalization](format.md#normalization)).

This identifier is checked for format only: no check digit is published for Portuguese passport numbers, so no
checksum is applied.

1. **Layout.** `letters_then_digits(s, 1, 6)`: one upper-case letter followed by
   six digits. A character that is not an ASCII digit or upper-case letter (including the
   empty string) is reported as `Characters`; a length other than 7 as `Length`; a digit
   among the first one or a letter among the last six characters as `Structure`.
2. Accept.

### letters_then_digits

`letters_then_digits(s, letters, digits)` checks that `s` is exactly `letters` upper-case
letters followed by `digits` digits, in this order:

1. `is_upper_alnum(s)` must hold (non-empty, only ASCII digits and upper-case letters), else
   report `Characters`.
2. `len(s)` must equal `letters + digits`, else report `Length` (`s` is ASCII after the first
   rule, so this counts characters).
3. `is_upper(s[0..letters])` and `is_digits(s[letters..])` must both hold, else report
   `Structure`.

```text
function letters_then_digits(s, letters, digits):
    if not is_upper_alnum(s):
        report Characters                                      # Characters
    if len(s) != letters + digits:
        report Length                                          # Length
    if not (is_upper(s[..letters]) and is_digits(s[letters..])):
        report Structure                                       # Structure
    accept
```

## Pseudocode

```text
function validate_compact(s):
    letters_then_digits(s, 1, 6)                            # Characters, Length, Structure
    accept
```

## Notes

- Format only; any one upper-case letter followed by six digits is accepted.
- Lower-case letters and non-ASCII characters fail the first rule and are `Characters`.
