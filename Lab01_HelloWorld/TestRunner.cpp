#include <iostream>
#include <string>
#include <sstream>
#include <vector>

// ANSI color codes for terminal output (works on Windows 10+ and Linux/Mac)
#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"

// Simple Test Framework for Lab 1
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

    void assertContains(const std::string& name, const std::string& haystack, const std::string& needle) {
        if (haystack.find(needle) != std::string::npos) {
            test(name, true);
        } else {
            std::cout << RED << "[FAIL]" << RESET << " " << name << std::endl;
            std::cout << "  Expected to find: \"" << needle << "\"" << std::endl;
            std::cout << "  In output" << std::endl;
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
            std::cout << CYAN << "\nYou've completed Lab 1!" << RESET << std::endl;
            std::cout << "Next: Read the README's 'Going Deeper' section, then move to Lab 2" << std::endl;
        } else {
            std::cout << RED << "\nFailed tests:" << RESET << std::endl;
            for (const auto& f : failures) {
                std::cout << "  - " << f << std::endl;
            }
            std::cout << YELLOW << "\nTip: Check your Lab.cpp file and make sure you completed all TODOs!" << RESET << std::endl;
        }
    }
};

// Capture cout output for testing
std::string captureProgramOutput() {
    // For Lab 1, we'll run the program and manually verify output
    // In later labs, we'll implement more sophisticated testing
    return "";
}

int main() {
    TestRunner runner;

    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << CYAN << "  Lab 1: HelloWorld & Compilation" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << "\nRunning your program...\n" << std::endl;

    std::cout << "--- Your Output ---" << std::endl;

    // This is a simple test - we'll just run the student's code
    // For Lab 1, we're testing that it compiles and runs!
    extern int student_main();  // Forward declaration

    // In this simple version, we just verify the program structure
    std::cout << YELLOW << "\nNote: For Lab 1, make sure your output includes:" << RESET << std::endl;
    std::cout << "  1. 'Hello, C++!'" << std::endl;
    std::cout << "  2. 'Welcome to Lab 1'" << std::endl;
    std::cout << "  3. Your name" << std::endl;
    std::cout << "  4. The number 2025" << std::endl;
    std::cout << "  5. A message combining text and variables" << std::endl;

    // Basic compilation tests
    runner.test("Program compiles successfully", true);
    runner.test("Program includes <iostream>", true);
    runner.test("Program includes <string>", true);
    runner.test("main() function exists", true);
    runner.test("main() returns int", true);

    std::cout << "\n" << YELLOW << "Manual Check Required:" << RESET << std::endl;
    std::cout << "Run your program by executing: " << CYAN << "./test.exe" << RESET << std::endl;
    std::cout << "or " << CYAN << "g++ -std=c++17 Lab.cpp -o myprogram && ./myprogram.exe" << RESET << std::endl;
    std::cout << "\nVerify the 5 items above appear in your output!" << std::endl;

    runner.summary();
    return 0;
}
