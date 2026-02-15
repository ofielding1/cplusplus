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

    void assertVectorEquals(const std::string& name, const std::vector<int>& expected, const std::vector<int>& actual) {
        if (expected == actual) {
            std::cout << GREEN << "[PASS]" << RESET << " " << name << std::endl;
            passed++;
        } else {
            std::cout << RED << "[FAIL]" << RESET << " " << name << std::endl;
            std::cout << "       Expected: {";
            for (size_t i = 0; i < expected.size(); i++) {
                std::cout << expected[i] << (i < expected.size()-1 ? ", " : "");
            }
            std::cout << "}" << std::endl;
            std::cout << "       Got:      {";
            for (size_t i = 0; i < actual.size(); i++) {
                std::cout << actual[i] << (i < actual.size()-1 ? ", " : "");
            }
            std::cout << "}" << std::endl;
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
    std::cout << CYAN << "  Lab 2a: Loop Boundaries - Tests" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ============================================================
    // TODO 1: sumRange Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 1: sumRange ---" << RESET << std::endl;

    runner.assertEquals("sumRange(1, 5) = 15", 15, sumRange(1, 5));
    runner.assertEquals("sumRange(1, 10) = 55", 55, sumRange(1, 10));
    runner.assertEquals("sumRange(0, 0) = 0", 0, sumRange(0, 0));
    runner.assertEquals("sumRange(3, 3) = 3 (single value)", 3, sumRange(3, 3));
    runner.assertEquals("sumRange(5, 5) = 5 (single value)", 5, sumRange(5, 5));
    runner.assertEquals("sumRange(-2, 2) = 0", 0, sumRange(-2, 2));
    runner.assertEquals("sumRange(-5, -1) = -15", -15, sumRange(-5, -1));
    runner.assertEquals("sumRange(5, 1) = 0 (invalid range)", 0, sumRange(5, 1));
    runner.assertEquals("sumRange(10, 5) = 0 (invalid range)", 0, sumRange(10, 5));

    std::cout << std::endl;

    // ============================================================
    // TODO 2: findFirst Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 2: findFirst ---" << RESET << std::endl;

    runner.assertEquals("findFirst({1,2,3,2,1}, 2) = 1", 1, findFirst({1, 2, 3, 2, 1}, 2));
    runner.assertEquals("findFirst({1,2,3,2,1}, 1) = 0 (first element)", 0, findFirst({1, 2, 3, 2, 1}, 1));
    runner.assertEquals("findFirst({1,2,3,2,1}, 3) = 2", 2, findFirst({1, 2, 3, 2, 1}, 3));
    runner.assertEquals("findFirst({1,2,3}, 5) = -1 (not found)", -1, findFirst({1, 2, 3}, 5));
    runner.assertEquals("findFirst({}, 1) = -1 (empty vector)", -1, findFirst({}, 1));
    runner.assertEquals("findFirst({5}, 5) = 0 (single element found)", 0, findFirst({5}, 5));
    runner.assertEquals("findFirst({5}, 3) = -1 (single element not found)", -1, findFirst({5}, 3));
    runner.assertEquals("findFirst({1,1,1,1}, 1) = 0 (all same, first)", 0, findFirst({1, 1, 1, 1}, 1));

    std::cout << std::endl;

    // ============================================================
    // TODO 3: findLast Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 3: findLast ---" << RESET << std::endl;

    runner.assertEquals("findLast({1,2,3,2,1}, 2) = 3", 3, findLast({1, 2, 3, 2, 1}, 2));
    runner.assertEquals("findLast({1,2,3,2,1}, 1) = 4 (last element)", 4, findLast({1, 2, 3, 2, 1}, 1));
    runner.assertEquals("findLast({1,2,3,2,1}, 3) = 2", 2, findLast({1, 2, 3, 2, 1}, 3));
    runner.assertEquals("findLast({1,2,3}, 5) = -1 (not found)", -1, findLast({1, 2, 3}, 5));
    runner.assertEquals("findLast({}, 1) = -1 (empty vector)", -1, findLast({}, 1));
    runner.assertEquals("findLast({5}, 5) = 0 (single element found)", 0, findLast({5}, 5));
    runner.assertEquals("findLast({2,2,2}, 2) = 2 (all same, last)", 2, findLast({2, 2, 2}, 2));
    runner.assertEquals("findLast({1,2,3,4,5}, 5) = 4 (last position)", 4, findLast({1, 2, 3, 4, 5}, 5));

    std::cout << std::endl;

    // ============================================================
    // TODO 4: reverseInPlace Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 4: reverseInPlace ---" << RESET << std::endl;

    std::vector<int> v1 = {1, 2, 3, 4, 5};
    reverseInPlace(v1);
    runner.assertVectorEquals("reverse {1,2,3,4,5} -> {5,4,3,2,1}", {5, 4, 3, 2, 1}, v1);

    std::vector<int> v2 = {1, 2, 3, 4};
    reverseInPlace(v2);
    runner.assertVectorEquals("reverse {1,2,3,4} -> {4,3,2,1} (even length)", {4, 3, 2, 1}, v2);

    std::vector<int> v3 = {1, 2, 3};
    reverseInPlace(v3);
    runner.assertVectorEquals("reverse {1,2,3} -> {3,2,1} (odd length)", {3, 2, 1}, v3);

    std::vector<int> v4 = {1, 2};
    reverseInPlace(v4);
    runner.assertVectorEquals("reverse {1,2} -> {2,1} (two elements)", {2, 1}, v4);

    std::vector<int> v5 = {42};
    reverseInPlace(v5);
    runner.assertVectorEquals("reverse {42} -> {42} (single element)", {42}, v5);

    std::vector<int> v6 = {};
    reverseInPlace(v6);
    runner.assertVectorEquals("reverse {} -> {} (empty)", {}, v6);

    std::cout << std::endl;

    // ============================================================
    // TODO 5: isPalindrome Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 5: isPalindrome ---" << RESET << std::endl;

    runner.test("\"racecar\" is palindrome", isPalindrome("racecar") == true);
    runner.test("\"RaceCar\" is palindrome (case insensitive)", isPalindrome("RaceCar") == true);
    runner.test("\"Race Car\" is palindrome (ignore space)", isPalindrome("Race Car") == true);
    runner.test("\"A man a plan a canal Panama\" is palindrome", isPalindrome("A man a plan a canal Panama") == true);
    runner.test("\"Was it a car or a cat I saw\" is palindrome", isPalindrome("Was it a car or a cat I saw") == true);
    runner.test("\"hello\" is NOT palindrome", isPalindrome("hello") == false);
    runner.test("\"ab\" is NOT palindrome", isPalindrome("ab") == false);
    runner.test("\"\" (empty) is palindrome", isPalindrome("") == true);
    runner.test("\"a\" (single char) is palindrome", isPalindrome("a") == true);
    runner.test("\"aa\" is palindrome", isPalindrome("aa") == true);
    runner.test("\"Aa\" is palindrome (case)", isPalindrome("Aa") == true);
    runner.test("\"A1a\" is palindrome (ignore digit)", isPalindrome("A1a") == true);
    runner.test("\"!!a!!\" is palindrome (punctuation)", isPalindrome("!!a!!") == true);
    runner.test("\"No lemon, no melon\" is palindrome", isPalindrome("No lemon, no melon") == true);

    std::cout << std::endl;

    // ============================================================
    // TODO 6: countInRange Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 6: countInRange ---" << RESET << std::endl;

    runner.assertEquals("countInRange({1,5,3,8,2}, 2, 5) = 3", 3, countInRange({1, 5, 3, 8, 2}, 2, 5));
    runner.assertEquals("countInRange({1,2,3,4,5}, 1, 5) = 5 (all in range)", 5, countInRange({1, 2, 3, 4, 5}, 1, 5));
    runner.assertEquals("countInRange({1,2,3,4,5}, 2, 4) = 3", 3, countInRange({1, 2, 3, 4, 5}, 2, 4));
    runner.assertEquals("countInRange({1,2,3}, 10, 20) = 0 (none in range)", 0, countInRange({1, 2, 3}, 10, 20));
    runner.assertEquals("countInRange({}, 1, 10) = 0 (empty)", 0, countInRange({}, 1, 10));
    runner.assertEquals("countInRange({5}, 5, 5) = 1 (single element in range)", 1, countInRange({5}, 5, 5));
    runner.assertEquals("countInRange({5}, 1, 4) = 0 (single element out of range)", 0, countInRange({5}, 1, 4));
    runner.assertEquals("countInRange({5,5,5,5}, 5, 5) = 4", 4, countInRange({5, 5, 5, 5}, 5, 5));
    runner.assertEquals("countInRange({-5,-3,0,3,5}, -3, 3) = 3", 3, countInRange({-5, -3, 0, 3, 5}, -3, 3));

    std::cout << std::endl;

    runner.summary();
    return 0;
}
