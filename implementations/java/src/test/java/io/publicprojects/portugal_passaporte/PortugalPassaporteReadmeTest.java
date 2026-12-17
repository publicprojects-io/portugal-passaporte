// The README's code examples, run as tests so that the README cannot drift from the code.
// Generated from the same snippets as the README.
package io.publicprojects.portugal_passaporte;

import static org.junit.jupiter.api.Assertions.*;

import java.util.List;
import java.util.Optional;
import org.junit.jupiter.api.Test;

class PortugalPassaporteReadmeTest {
    /** README: 1. Validate what the user typed */
    @Test
    void tutorial1() {
        String typed = "C123456";
        if (PortugalPassaporte.validate(typed).isEmpty()) {
            // Accept the value.
        }
        assertTrue(PortugalPassaporte.isValid(typed));
    }

    /** README: 2. Tell the user what is wrong */
    @Test
    void tutorial2() {
        java.util.function.Function<ErrorKind, String> message = error -> switch (error) {
                case CHARACTERS -> "This number contains characters that are not allowed.";
                case LENGTH -> "This number has the wrong number of characters.";
                case CHECKSUM -> "This number looks mistyped: its check digit does not match.";
                case DATE -> "The date of birth in this number is not a real date.";
                case STRUCTURE -> "This number does not follow the issuing rules.";
        };

        Optional<ErrorKind> error = PortugalPassaporte.validate("\u00a7123456");
        assertEquals("This number contains characters that are not allowed.", error.map(message).orElse(""));
    }

    /** README: 3. Keep the validated value */
    @Test
    void tutorial3() {
        PortugalPassaporte id = PortugalPassaporte.parse("C123456");
        assertEquals("C123456", id.value());
        assertEquals("stored 7 characters", "stored " + id.value().length() + " characters");
    }

    /** README: 4. Normalize before storing */
    @Test
    void tutorial4() {
        assertEquals("C123456", PortugalPassaporte.compact("C123456"));
    }

    /** README: 5. Check many values at once */
    @Test
    void tutorial5() {
        List<String> inputs = List.of("C123456", "\u00a7123456", "");
        List<String> accepted = inputs.stream().filter(PortugalPassaporte::isValid).toList();
        assertEquals(List.of("C123456"), accepted);

        long problems = inputs.stream().map(PortugalPassaporte::validate).filter(Optional::isPresent).count();
        assertEquals(2, problems);
    }

    /** README: 6. Catch an invalid value */
    @Test
    void tutorial6() {
        IdentifierException thrown = assertThrows(IdentifierException.class, () -> PortugalPassaporte.parse("\u00a7123456"));
        assertEquals(ErrorKind.CHARACTERS, thrown.kind());
        assertTrue(PortugalPassaporte.tryParse("\u00a7123456").isEmpty());
    }
}
