<?php

declare(strict_types=1);

namespace PublicProjects\PortugalPassaporte\Tests;

use PHPUnit\Framework\Attributes\DataProvider;
use PHPUnit\Framework\TestCase;
use PublicProjects\PortugalPassaporte\ErrorKind;
use PublicProjects\PortugalPassaporte\IdentifierException;
use PublicProjects\PortugalPassaporte\PortugalPassaporte;

final class PortugalPassaporteTest extends TestCase
{
    /**
     * Every worked example in spec/index.md, with its documented result (null when valid).
     *
     * @return list<array{string, ?ErrorKind}>
     */
    public static function worked(): array
    {
        return [
            ['C123456', null],
            ['C12345', ErrorKind::Length],
            ['0123456', ErrorKind::Structure],
            ['§123456', ErrorKind::Characters],
        ];
    }

    /**
     * Asserts the result of validate for one value; a null expected kind means valid.
     */
    private function expect(string $value, ?ErrorKind $expected): void
    {
        self::assertSame($expected, PortugalPassaporte::validate($value), $value);
    }

    public function testExampleIsValidAndEveryConstructorAgrees(): void
    {
        $this->expect('C123456', null);
        self::assertTrue(PortugalPassaporte::isValid('C123456'));
        $id = PortugalPassaporte::parse('C123456');
        self::assertSame(PortugalPassaporte::compact('C123456'), $id->value());
        self::assertSame('C123456', $id->value());
        self::assertSame($id->value(), (string) $id);
        $again = PortugalPassaporte::tryParse('C123456');
        self::assertNotNull($again);
        self::assertTrue($id->equals($again));
        self::assertTrue($id->equals(PortugalPassaporte::parse(PortugalPassaporte::compact('C123456'))));
        self::assertFalse($id->equals($id->value()));
        self::assertSame('"C123456"', json_encode($id, JSON_UNESCAPED_UNICODE | JSON_UNESCAPED_SLASHES));
    }

    #[DataProvider('worked')]
    public function testWorkedExamples(string $value, ?ErrorKind $expected): void
    {
        $this->expect($value, $expected);
        self::assertSame($expected === null, PortugalPassaporte::isValid($value));
        if ($expected === null) {
            self::assertSame(PortugalPassaporte::compact($value), PortugalPassaporte::parse($value)->value());
        } else {
            try {
                PortugalPassaporte::parse($value);
                self::fail('parse accepted an invalid value');
            } catch (IdentifierException $e) {
                self::assertSame($expected, $e->kind());
            }
            self::assertNull(PortugalPassaporte::tryParse($value));
        }
    }

    #[DataProvider('worked')]
    public function testCompactIsIdempotent(string $value, ?ErrorKind $expected): void
    {
        $once = PortugalPassaporte::compact($value);
        self::assertSame($once, PortugalPassaporte::compact($once));
        $this->expect($once, $expected);
    }

    public function testValidationIsTotal(): void
    {
        $chars = preg_split('//u', 'C123456', -1, PREG_SPLIT_NO_EMPTY);
        self::assertIsArray($chars);
        $n = count($chars);
        $values = [];
        for ($i = 0; $i < $n; $i++) {
            foreach (['é', '€', '𝟘', "\0", 'a', 'Z', '-', ' '] as $replacement) {
                $copy = $chars;
                $copy[$i] = $replacement;
                $values[] = implode('', $copy);
            }
        }
        for ($i = 0; $i + 1 < $n; $i++) {
            foreach (['é', 'ß', 'Ñ', '𝟘'] as $replacement) {
                $values[] = implode('', array_slice($chars, 0, $i)) . $replacement . implode('', array_slice($chars, $i + 2));
            }
        }
        for ($k = 0; $k < 40; $k++) {
            foreach (['0', '9', 'A', 'é', '€', '§'] as $c) {
                $values[] = str_repeat($c, $k);
            }
        }
        // Invalid UTF-8 is a PHP string too.
        $values[] = "\xff\xfe";
        foreach ($values as $value) {
            $result = PortugalPassaporte::validate($value);
            self::assertSame($result === null, PortugalPassaporte::isValid($value));
            $once = PortugalPassaporte::compact($value);
            self::assertSame($once, PortugalPassaporte::compact($once));
            self::assertSame($result, PortugalPassaporte::validate($once));
        }
    }

    public function testErrorsNameTheRuleAndNeverEchoTheInput(): void
    {
        $this->expect('§123456', ErrorKind::Characters);
        try {
            PortugalPassaporte::parse('§123456');
            self::fail('parse accepted an invalid value');
        } catch (IdentifierException $e) {
            self::assertSame(ErrorKind::Characters, $e->kind());
            self::assertSame(ErrorKind::Characters->description(), $e->getMessage());
            self::assertStringNotContainsString('§', $e->getMessage());
        }
        self::assertSame('the check digit or check letter does not match', ErrorKind::Checksum->description());
        self::assertSame(
            [ErrorKind::Characters, ErrorKind::Length, ErrorKind::Checksum, ErrorKind::Date, ErrorKind::Structure],
            ErrorKind::cases(),
        );
        foreach (ErrorKind::cases() as $kind) {
            self::assertSame($kind->name, $kind->value);
        }
    }

    // Scheme-specific cases, ported from the Rust crate's tests.

    public function testCoversWorkedCases(): void
    {
        $this->expect('C12345', ErrorKind::Length);
        $this->expect('0123456', ErrorKind::Structure);
    }
}
