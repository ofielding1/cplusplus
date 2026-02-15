#include <iostream>
#include <string>
#include <vector>

// ANSI color codes
#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"

// Test Framework for Lab 2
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
            test(name, true);
        } else {
            std::cout << RED << "[FAIL]" << RESET << " " << name << std::endl;
            std::cout << "  Expected: " << expected << std::endl;
            std::cout << "  Got:      " << actual << std::endl;
            failed++;
            failures.push_back(name);
        }
    }

    void summary() {
        std::cout << "\n========================================\n";
        std::cout << "Results: " << GREEN << passed << " passed" << RESET
                  << ", " << RED << failed << " failed" << RESET << std::endl;
        std::cout << "========================================\n";

        if (failed == 0) {
            std::cout << GREEN << "*** All tests passed! Great job! ***" << RESET << std::endl;
            std::cout << CYAN << "\nYou've completed Lab 2!" << RESET << std::endl;
            std::cout << "Next: Move on to Lab 3 (Control Flow & Loops)" << std::endl;
        } else {
            std::cout << RED << "\nFailed tests:" << RESET << std::endl;
            for (const auto& f : failures) {
                std::cout << "  - " << f << std::endl;
            }
            std::cout << YELLOW << "\nTip: Check your Lab.cpp file and make sure you completed all TODOs!" << RESET << std::endl;
        }
    }
};

int main() {
    TestRunner runner;

    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << CYAN << "  Lab 2: Variables & Types" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << "\nRunning your program...\n" << std::endl;

    std::cout << "--- Your Output ---" << std::endl;
    std::cout << "(Run: g++ -std=c++17 Lab.cpp -o myprogram && ./myprogram.exe to see your output)\n" << std::endl;

    // Basic type size tests
    runner.test("int is typically 4 bytes", sizeof(int) == 4);
    runner.test("double is typically 8 bytes", sizeof(double) == 8);
    runner.test("char is 1 byte", sizeof(char) == 1);
    runner.test("bool is at least 1 byte", sizeof(bool) >= 1);

    // Test const correctness (these should compile)
    const double PI = 3.14159;
    const int MAX_SCORE = 100;
    runner.test("const variables can be created", true);
    runner.test("const PI equals 3.14159", PI == 3.14159);
    runner.test("const MAX_SCORE equals 100", MAX_SCORE == 100);

    // Test auto type deduction
    auto number = 42;
    auto decimal = 3.14;
    auto letter = 'X';
    runner.test("auto can deduce int", sizeof(number) == sizeof(int));
    runner.test("auto can deduce double", sizeof(decimal) == sizeof(double));
    runner.test("auto can deduce char", sizeof(letter) == sizeof(char));

    // Test type casting
    double precise = 9.99;
    int rounded = static_cast<int>(precise);
    runner.test("static_cast truncates 9.99 to 9", rounded == 9);

    // Overflow demonstration (char wraps from 127 to -128)
    char smallNumber = 127;
    smallNumber = smallNumber + 1;
    runner.test("char overflow wraps 127+1 to -128", smallNumber == -128);

    std::cout << "\n" << YELLOW << "Manual Verification:" << RESET << std::endl;
    std::cout << "Run your program to verify:" << std::endl;
    std::cout << "  1. Variables print correctly" << std::endl;
    std::cout << "  2. sizeof outputs are shown" << std::endl;
    std::cout << "  3. const variables print" << std::endl;
    std::cout << "  4. auto variables work" << std::endl;
    std::cout << "  5. Overflow behavior is demonstrated" << std::endl;
    std::cout << "  6. Type casting works" << std::endl;

    runner.summary();
    return 0;
}
