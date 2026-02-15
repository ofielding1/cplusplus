#include <iostream>
#include <string>
#include <vector>

#define TESTING
#include "Lab.cpp"

// ANSI color codes
#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"

class TestRunner {
private:
    int passed = 0;
    int failed = 0;
    std::vector<std::string> failures;

public:
    void test(const std::string& name, bool condition) {
        if (condition) {
            std::cout << GREEN << "[PASS]" << RESET << " " << name << std::endl;
            passed++;
        } else {
            std::cout << RED << "[FAIL]" << RESET << " " << name << std::endl;
            failed++;
            failures.push_back(name);
        }
    }

    template<typename T>
    void assertEquals(const std::string& name, const T& expected, const T& actual) {
        if (expected == actual) {
            std::cout << GREEN << "[PASS]" << RESET << " " << name << std::endl;
            passed++;
        } else {
            std::cout << RED << "[FAIL]" << RESET << " " << name << std::endl;
            std::cout << "       Expected: " << expected << ", Got: " << actual << std::endl;
            failed++;
            failures.push_back(name);
        }
    }

    void summary() {
        std::cout << std::endl;
        std::cout << CYAN << "========================================" << RESET << std::endl;
        std::cout << "Tests passed: " << GREEN << passed << RESET << std::endl;
        std::cout << "Tests failed: " << (failed > 0 ? RED : GREEN) << failed << RESET << std::endl;

        if (failed > 0) {
            std::cout << std::endl << "Failed tests:" << std::endl;
            for (const auto& f : failures) {
                std::cout << RED << "  - " << f << RESET << std::endl;
            }
        } else {
            std::cout << std::endl << GREEN << "All tests passed!" << RESET << std::endl;
        }
        std::cout << CYAN << "========================================" << RESET << std::endl;
    }
};

int main() {
    TestRunner runner;

    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << CYAN << "  Lab 1a: Boolean Logic - Tests" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ============================================================
    // TODO 1: isValidPassword Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 1: isValidPassword ---" << RESET << std::endl;

    // Valid passwords
    runner.test("Password1 is valid (has upper, digit, length>=8)", isValidPassword("Password1") == true);
    runner.test("MyPass99 is valid", isValidPassword("MyPass99") == true);
    runner.test("ABCD1234 is valid", isValidPassword("ABCD1234") == true);

    // Missing uppercase
    runner.test("password1 invalid (no uppercase)", isValidPassword("password1") == false);
    runner.test("12345678 invalid (no uppercase)", isValidPassword("12345678") == false);

    // Missing digit
    runner.test("Password invalid (no digit)", isValidPassword("Password") == false);
    runner.test("ABCDEFGH invalid (no digit)", isValidPassword("ABCDEFGH") == false);

    // Too short
    runner.test("Pass1 invalid (too short)", isValidPassword("Pass1") == false);
    runner.test("Ab1 invalid (way too short)", isValidPassword("Ab1") == false);

    // Edge case: exactly 8 characters
    runner.test("Abcdefg1 valid (exactly 8 chars)", isValidPassword("Abcdefg1") == true);

    std::cout << std::endl;

    // ============================================================
    // TODO 2: isVowel Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 2: isVowel ---" << RESET << std::endl;

    // Lowercase vowels
    runner.test("'a' is vowel", isVowel('a') == true);
    runner.test("'e' is vowel", isVowel('e') == true);
    runner.test("'i' is vowel", isVowel('i') == true);
    runner.test("'o' is vowel", isVowel('o') == true);
    runner.test("'u' is vowel", isVowel('u') == true);

    // Uppercase vowels
    runner.test("'A' is vowel", isVowel('A') == true);
    runner.test("'E' is vowel", isVowel('E') == true);
    runner.test("'I' is vowel", isVowel('I') == true);
    runner.test("'O' is vowel", isVowel('O') == true);
    runner.test("'U' is vowel", isVowel('U') == true);

    // Consonants
    runner.test("'b' is NOT vowel", isVowel('b') == false);
    runner.test("'Z' is NOT vowel", isVowel('Z') == false);
    runner.test("'x' is NOT vowel", isVowel('x') == false);

    // Non-letters
    runner.test("'1' is NOT vowel", isVowel('1') == false);
    runner.test("' ' is NOT vowel", isVowel(' ') == false);

    std::cout << std::endl;

    // ============================================================
    // TODO 3: isLeapYear Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 3: isLeapYear ---" << RESET << std::endl;

    // Divisible by 400 (leap year)
    runner.test("2000 is leap year (div by 400)", isLeapYear(2000) == true);
    runner.test("1600 is leap year (div by 400)", isLeapYear(1600) == true);

    // Divisible by 100 but not 400 (NOT leap year)
    runner.test("1900 is NOT leap year (div by 100, not 400)", isLeapYear(1900) == false);
    runner.test("2100 is NOT leap year (div by 100, not 400)", isLeapYear(2100) == false);
    runner.test("1800 is NOT leap year", isLeapYear(1800) == false);

    // Divisible by 4 but not 100 (leap year)
    runner.test("2024 is leap year (div by 4, not 100)", isLeapYear(2024) == true);
    runner.test("2020 is leap year", isLeapYear(2020) == true);
    runner.test("1996 is leap year", isLeapYear(1996) == true);

    // Not divisible by 4 (NOT leap year)
    runner.test("2023 is NOT leap year", isLeapYear(2023) == false);
    runner.test("2019 is NOT leap year", isLeapYear(2019) == false);
    runner.test("1999 is NOT leap year", isLeapYear(1999) == false);

    std::cout << std::endl;

    // ============================================================
    // TODO 4: canRide Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 4: canRide ---" << RESET << std::endl;

    // Tall enough (any age)
    runner.test("height=48, age=5 CAN ride (meets height)", canRide(48, 5) == true);
    runner.test("height=50, age=8 CAN ride (exceeds height)", canRide(50, 8) == true);
    runner.test("height=60, age=6 CAN ride (very tall)", canRide(60, 6) == true);

    // Age exception (>= 12 AND height >= 42)
    runner.test("height=42, age=12 CAN ride (meets exception)", canRide(42, 12) == true);
    runner.test("height=45, age=14 CAN ride (exceeds exception)", canRide(45, 14) == true);

    // Fails age exception (too young)
    runner.test("height=45, age=10 CANNOT ride (too young for exception)", canRide(45, 10) == false);
    runner.test("height=42, age=11 CANNOT ride (age 11 < 12)", canRide(42, 11) == false);

    // Fails age exception (too short)
    runner.test("height=40, age=15 CANNOT ride (too short even with age)", canRide(40, 15) == false);
    runner.test("height=41, age=20 CANNOT ride (41 < 42)", canRide(41, 20) == false);

    // Too short and too young
    runner.test("height=40, age=8 CANNOT ride", canRide(40, 8) == false);

    std::cout << std::endl;

    // ============================================================
    // TODO 5: isValidTriangle Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 5: isValidTriangle ---" << RESET << std::endl;

    // Valid triangles
    runner.test("3,4,5 is valid triangle", isValidTriangle(3, 4, 5) == true);
    runner.test("5,4,3 is valid (order shouldn't matter)", isValidTriangle(5, 4, 3) == true);
    runner.test("1,1,1 is valid (equilateral)", isValidTriangle(1, 1, 1) == true);
    runner.test("5,5,5 is valid (equilateral)", isValidTriangle(5, 5, 5) == true);
    runner.test("2,3,4 is valid", isValidTriangle(2, 3, 4) == true);

    // Invalid: sum equals third side (degenerate)
    runner.test("1,2,3 is INVALID (1+2=3, not >)", isValidTriangle(1, 2, 3) == false);
    runner.test("3,2,1 is INVALID (order variation)", isValidTriangle(3, 2, 1) == false);
    runner.test("5,5,10 is INVALID (5+5=10)", isValidTriangle(5, 5, 10) == false);

    // Invalid: sum less than third side
    runner.test("1,1,3 is INVALID (1+1<3)", isValidTriangle(1, 1, 3) == false);
    runner.test("1,2,10 is INVALID", isValidTriangle(1, 2, 10) == false);

    // Invalid: zero or negative sides
    runner.test("0,4,5 is INVALID (zero side)", isValidTriangle(0, 4, 5) == false);
    runner.test("-1,2,2 is INVALID (negative)", isValidTriangle(-1, 2, 2) == false);
    runner.test("3,-4,5 is INVALID (negative)", isValidTriangle(3, -4, 5) == false);

    std::cout << std::endl;

    // ============================================================
    // TODO 6: isInRange Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 6: isInRange ---" << RESET << std::endl;

    // Inclusive tests [min, max]
    runner.test("5 in [1,10] inclusive = true", isInRange(5, 1, 10, true) == true);
    runner.test("1 in [1,10] inclusive = true (left boundary)", isInRange(1, 1, 10, true) == true);
    runner.test("10 in [1,10] inclusive = true (right boundary)", isInRange(10, 1, 10, true) == true);
    runner.test("0 in [1,10] inclusive = false (below)", isInRange(0, 1, 10, true) == false);
    runner.test("11 in [1,10] inclusive = false (above)", isInRange(11, 1, 10, true) == false);

    // Exclusive tests (min, max)
    runner.test("5 in (1,10) exclusive = true", isInRange(5, 1, 10, false) == true);
    runner.test("1 in (1,10) exclusive = false (boundary excluded)", isInRange(1, 1, 10, false) == false);
    runner.test("10 in (1,10) exclusive = false (boundary excluded)", isInRange(10, 1, 10, false) == false);
    runner.test("2 in (1,10) exclusive = true (just inside)", isInRange(2, 1, 10, false) == true);
    runner.test("9 in (1,10) exclusive = true (just inside)", isInRange(9, 1, 10, false) == true);

    // Edge case: single-point range
    runner.test("5 in [5,5] inclusive = true", isInRange(5, 5, 5, true) == true);
    runner.test("5 in (5,5) exclusive = false (empty range)", isInRange(5, 5, 5, false) == false);

    std::cout << std::endl;

    runner.summary();
    return 0;
}
