import Foundation
import XCTest
import PublicProjectsPortugalPassaporte

final class PortugalPassaporteTests: XCTestCase {
    /// Every worked example in spec/index.md, with its documented result (nil when valid).
    let worked: [(String, ErrorKind?)] = [
        ("C123456", nil),
        ("C12345", .length),
        ("0123456", .structure),
        ("§123456", .characters),
    ]

    /// Asserts the result of `validate` for one value; nil means valid.
    func expect(_ value: String, _ want: ErrorKind?, file: StaticString = #filePath, line: UInt = #line) {
        XCTAssertEqual(PortugalPassaporte.validate(value), want, "validate(\(value.debugDescription))", file: file, line: line)
    }

    /// Asserts that two strings have the same UTF-8 bytes (String == would allow canonical
    /// equivalents).
    func sameBytes(_ a: String, _ b: String, file: StaticString = #filePath, line: UInt = #line) {
        XCTAssertEqual(Array(a.utf8), Array(b.utf8), "\(a.debugDescription) != \(b.debugDescription)", file: file, line: line)
    }

    func testExampleIsValidAndEveryConstructorAgrees() throws {
        expect("C123456", nil)
        XCTAssertTrue(PortugalPassaporte.isValid("C123456"))
        let id = try PortugalPassaporte.parse("C123456")
        sameBytes(id.value, PortugalPassaporte.compact("C123456"))
        sameBytes(id.value, "C123456")
        sameBytes(id.description, id.value)
        XCTAssertEqual(PortugalPassaporte("C123456"), id)
        XCTAssertEqual(PortugalPassaporte(id.description), id)
        XCTAssertEqual(try PortugalPassaporte.parse(PortugalPassaporte.compact("C123456")), id, "two spellings of one identifier differ")
        XCTAssertEqual(Set([id, try PortugalPassaporte.parse(PortugalPassaporte.compact("C123456"))]).count, 1)
        XCTAssertFalse(id < id)
        let data = try JSONEncoder().encode([id])
        let encoder = JSONEncoder()
        encoder.outputFormatting = .withoutEscapingSlashes
        XCTAssertEqual(String(decoding: try encoder.encode([id]), as: UTF8.self), "[\"C123456\"]")
        XCTAssertEqual(try JSONDecoder().decode([PortugalPassaporte].self, from: data), [id])
        XCTAssertThrowsError(try JSONDecoder().decode([PortugalPassaporte].self, from: Data("[\"§123456\"]".utf8)))
    }

    func testWorkedExamples() {
        for (value, want) in worked {
            expect(value, want)
            XCTAssertEqual(PortugalPassaporte.isValid(value), want == nil, "isValid(\(value.debugDescription)) disagrees with validate")
            XCTAssertEqual(PortugalPassaporte(value) == nil, want != nil)
            do {
                let id = try PortugalPassaporte.parse(value)
                XCTAssertNil(want, "parse(\(value.debugDescription)) accepted")
                sameBytes(id.value, PortugalPassaporte.compact(value))
            } catch {
                XCTAssertEqual(error as? ErrorKind, want, "parse(\(value.debugDescription)) threw \(error)")
            }
        }
    }

    func testCompactIsIdempotent() {
        for (value, want) in worked {
            let once = PortugalPassaporte.compact(value)
            sameBytes(PortugalPassaporte.compact(once), once)
            expect(once, want)
        }
    }

    func testValidationIsTotal() {
        let scalars = Array("C123456".unicodeScalars)
        let replacements: [Unicode.Scalar] = ["é", "€", "𝟘", "\u{0}", "a", "Z", "-", " ", "\u{301}"]
        for i in scalars.indices {
            for r in replacements {
                var copied = scalars
                copied[i] = r
                let value = String(String.UnicodeScalarView(copied))
                _ = PortugalPassaporte.validate(value)
                _ = PortugalPassaporte.compact(value)
                _ = PortugalPassaporte(value)
            }
        }
        for i in 0..<max(scalars.count - 1, 0) {
            for r in ["é", "ß", "Ñ", "𝟘", "e\u{301}", "🇬🇧"] {
                let value = String(String.UnicodeScalarView(scalars[..<i])) + r + String(String.UnicodeScalarView(scalars[(i + 2)...]))
                _ = PortugalPassaporte.validate(value)
            }
        }
        for n in 0..<40 {
            for c in ["0", "9", "A", "é", "€", "§"] {
                _ = PortugalPassaporte.validate(String(repeating: c, count: n))
            }
        }
        // Swift strings are always valid Unicode; decoding invalid UTF-8 gives U+FFFD.
        _ = PortugalPassaporte.validate(String(decoding: [0xFF, 0xFE], as: UTF8.self))
    }

    func testErrorsNameTheRuleAndNeverEchoTheInput() {
        let error = PortugalPassaporte.validate("§123456")
        XCTAssertEqual(error, .characters)
        XCTAssertEqual(error?.description, "characters that cannot appear in this identifier")
        XCTAssertFalse(String(describing: error).contains("§"))
        XCTAssertEqual(ErrorKind.checksum.description, "the check digit or check letter does not match")
        XCTAssertEqual(ErrorKind.allCases.map(\.rawValue), ["Characters", "Length", "Checksum", "Date", "Structure"])
    }

    // Scheme-specific cases, ported from the Rust crate's tests.

    func testCoversWorkedCases() {
        expect("C12345", .length)
        expect("0123456", .structure)
    }
}
