#define TESTING  // This prevents Lab.cpp's main() from compiling
#include "Lab.cpp"

#include <iostream>
#include <string>
#include <vector>
#include <cctype>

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
            test(name, true);
        } else {
            std::cout << RED << "[FAIL]" << RESET << " " << name << std::endl;
            std::cout << "       Expected: " << expected << std::endl;
            std::cout << "       Got:      " << actual << std::endl;
            failed++;
            failures.push_back(name);
        }
    }

    void assertVectorEquals(const std::string& name,
                           const std::vector<int>& expected,
                           const std::vector<int>& actual) {
        if (expected == actual) {
            test(name, true);
        } else {
            std::cout << RED << "[FAIL]" << RESET << " " << name << std::endl;
            std::cout << "       Expected: {";
            for (size_t i = 0; i < expected.size(); i++) {
                std::cout << expected[i];
                if (i < expected.size() - 1) std::cout << ", ";
            }
            std::cout << "}" << std::endl;
            std::cout << "       Got:      {";
            for (size_t i = 0; i < actual.size(); i++) {
                std::cout << actual[i];
                if (i < actual.size() - 1) std::cout << ", ";
            }
            std::cout << "}" << std::endl;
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
            std::cout << CYAN << "\nYou've completed Lab 3!" << RESET << std::endl;
            std::cout << "Next: Move on to Lab 4 (Functions & Overloading)" << std::endl;
        } else {
            std::cout << RED << "\nFailed tests:" << RESET << std::endl;
            for (const auto& f : failures) {
                std::cout << "  - " << f << std::endl;
            }
            std::cout << YELLOW << "\nTip: Complete the TODO functions in Lab.cpp!" << RESET << std::endl;
        }
    }
};

int main() {
    TestRunner runner;

    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << CYAN << "  Lab 3: Control Flow & Loops - Tests" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ===== TODO 1: getGrade =====
    std::cout << YELLOW << "--- TODO 1: getGrade ---" << RESET << std::endl;
    runner.assertEquals("getGrade(95) returns \"A\"", std::string("A"), getGrade(95));
    runner.assertEquals("getGrade(90) returns \"A\"", std::string("A"), getGrade(90));
    runner.assertEquals("getGrade(85) returns \"B\"", std::string("B"), getGrade(85));
    runner.assertEquals("getGrade(80) returns \"B\"", std::string("B"), getGrade(80));
    runner.assertEquals("getGrade(75) returns \"C\"", std::string("C"), getGrade(75));
    runner.assertEquals("getGrade(65) returns \"D\"", std::string("D"), getGrade(65));
    runner.assertEquals("getGrade(55) returns \"F\"", std::string("F"), getGrade(55));

    // ===== TODO 2: isLoanApproved =====
    std::cout << YELLOW << "\n--- TODO 2: isLoanApproved ---" << RESET << std::endl;
    runner.test("isLoanApproved(25, 50000) returns true", isLoanApproved(25, 50000) == true);
    runner.test("isLoanApproved(18, 30000) returns true", isLoanApproved(18, 30000) == true);
    runner.test("isLoanApproved(17, 50000) returns false (too young)", isLoanApproved(17, 50000) == false);
    runner.test("isLoanApproved(25, 20000) returns false (low salary)", isLoanApproved(25, 20000) == false);
    runner.test("isLoanApproved(17, 20000) returns false (both fail)", isLoanApproved(17, 20000) == false);

    // ===== TODO 3: getMenuResponse =====
    std::cout << YELLOW << "\n--- TODO 3: getMenuResponse ---" << RESET << std::endl;
    runner.assertEquals("getMenuResponse('A')", std::string("Starting new game..."), getMenuResponse('A'));
    runner.assertEquals("getMenuResponse('B')", std::string("Loading saved game..."), getMenuResponse('B'));
    runner.assertEquals("getMenuResponse('C')", std::string("Opening settings..."), getMenuResponse('C'));
    runner.assertEquals("getMenuResponse('Q')", std::string("Goodbye!"), getMenuResponse('Q'));
    runner.assertEquals("getMenuResponse('X') (invalid)", std::string("Invalid choice"), getMenuResponse('X'));
    runner.assertEquals("getMenuResponse('Z') (invalid)", std::string("Invalid choice"), getMenuResponse('Z'));

    // ===== TODO 4: getNumbersOneToFive =====
    std::cout << YELLOW << "\n--- TODO 4: getNumbersOneToFive ---" << RESET << std::endl;
    std::vector<int> expected1to5 = {1, 2, 3, 4, 5};
    runner.assertVectorEquals("getNumbersOneToFive() returns {1,2,3,4,5}", expected1to5, getNumbersOneToFive());

    // ===== TODO 5: getEvenNumbers =====
    std::cout << YELLOW << "\n--- TODO 5: getEvenNumbers ---" << RESET << std::endl;
    std::vector<int> expectedEvens = {2, 4, 6, 8, 10};
    runner.assertVectorEquals("getEvenNumbers() returns {2,4,6,8,10}", expectedEvens, getEvenNumbers());

    // ===== TODO 6: getCountdown =====
    std::cout << YELLOW << "\n--- TODO 6: getCountdown ---" << RESET << std::endl;
    std::vector<int> expectedCountdown = {5, 4, 3, 2, 1};
    runner.assertVectorEquals("getCountdown() returns {5,4,3,2,1}", expectedCountdown, getCountdown());

    // ===== TODO 7: getAttempts =====
    std::cout << YELLOW << "\n--- TODO 7: getAttempts ---" << RESET << std::endl;
    std::vector<int> expectedAttempts = {1, 2, 3};
    runner.assertVectorEquals("getAttempts() returns {1,2,3}", expectedAttempts, getAttempts());

    // ===== TODO 8: uppercaseFruits =====
    std::cout << YELLOW << "\n--- TODO 8: uppercaseFruits ---" << RESET << std::endl;
    std::vector<std::string> fruits = {"apple", "banana", "cherry"};
    std::vector<std::string> expectedUpper = {"APPLE", "BANANA", "CHERRY"};
    std::vector<std::string> actualUpper = uppercaseFruits(fruits);
    runner.test("uppercaseFruits returns correct count", actualUpper.size() == 3);
    if (actualUpper.size() >= 1) runner.assertEquals("uppercaseFruits[0] is \"APPLE\"", std::string("APPLE"), actualUpper[0]);
    if (actualUpper.size() >= 2) runner.assertEquals("uppercaseFruits[1] is \"BANANA\"", std::string("BANANA"), actualUpper[1]);
    if (actualUpper.size() >= 3) runner.assertEquals("uppercaseFruits[2] is \"CHERRY\"", std::string("CHERRY"), actualUpper[2]);

    // ===== TODO 9: multiplicationTable =====
    std::cout << YELLOW << "\n--- TODO 9: multiplicationTable ---" << RESET << std::endl;
    auto table = multiplicationTable();
    runner.test("multiplicationTable has 3 rows", table.size() == 3);
    if (table.size() >= 1) runner.assertVectorEquals("Row 1 is {1,2,3}", std::vector<int>{1,2,3}, table[0]);
    if (table.size() >= 2) runner.assertVectorEquals("Row 2 is {2,4,6}", std::vector<int>{2,4,6}, table[1]);
    if (table.size() >= 3) runner.assertVectorEquals("Row 3 is {3,6,9}", std::vector<int>{3,6,9}, table[2]);

    // ===== TODO 10: filterWithBreakContinue =====
    std::cout << YELLOW << "\n--- TODO 10: filterWithBreakContinue ---" << RESET << std::endl;
    std::vector<int> expectedFilter = {1, 2, 3, 4, 6, 7};
    runner.assertVectorEquals("filterWithBreakContinue() returns {1,2,3,4,6,7}", expectedFilter, filterWithBreakContinue());

    runner.summary();
    return 0;
}
