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
    std::cout << CYAN << "  Lab 5a: Integration Challenge - Tests" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ============================================================
    // TODO 1: parseNumbers Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 1: parseNumbers ---" << RESET << std::endl;

    runner.assertVectorEquals("parseNumbers(\"abc123def456\")", {123, 456}, parseNumbers("abc123def456"));
    runner.assertVectorEquals("parseNumbers(\"The answer is 42\")", {42}, parseNumbers("The answer is 42"));
    runner.assertVectorEquals("parseNumbers(\"-5 and -10\")", {-5, -10}, parseNumbers("-5 and -10"));
    runner.assertVectorEquals("parseNumbers(\"no numbers\")", {}, parseNumbers("no numbers here"));
    runner.assertVectorEquals("parseNumbers(\"\")", {}, parseNumbers(""));
    runner.assertVectorEquals("parseNumbers(\"5\")", {5}, parseNumbers("5"));
    runner.assertVectorEquals("parseNumbers(\"  123  \")", {123}, parseNumbers("  123  "));
    runner.assertVectorEquals("parseNumbers(\"12-34\")", {12, -34}, parseNumbers("12-34"));
    runner.assertVectorEquals("parseNumbers(\"-1\")", {-1}, parseNumbers("-1"));
    runner.assertVectorEquals("parseNumbers(\"0\")", {0}, parseNumbers("0"));
    runner.assertVectorEquals("parseNumbers(\"a1b2c3\")", {1, 2, 3}, parseNumbers("a1b2c3"));

    std::cout << std::endl;

    // ============================================================
    // TODO 2: compressString Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 2: compressString ---" << RESET << std::endl;

    runner.assertEquals("compressString(\"aaabbc\")", std::string("a3b2c1"), compressString("aaabbc"));
    runner.assertEquals("compressString(\"abc\")", std::string("a1b1c1"), compressString("abc"));
    runner.assertEquals("compressString(\"aaa\")", std::string("a3"), compressString("aaa"));
    runner.assertEquals("compressString(\"\")", std::string(""), compressString(""));
    runner.assertEquals("compressString(\"a\")", std::string("a1"), compressString("a"));
    runner.assertEquals("compressString(\"aabbaa\")", std::string("a2b2a2"), compressString("aabbaa"));
    runner.assertEquals("compressString(\"aaAAaa\")", std::string("a2A2a2"), compressString("aaAAaa"));
    runner.assertEquals("compressString(\"abba\")", std::string("a1b2a1"), compressString("abba"));

    std::cout << std::endl;

    // ============================================================
    // TODO 3: isAnagram Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 3: isAnagram ---" << RESET << std::endl;

    runner.test("isAnagram(\"listen\", \"silent\")", isAnagram("listen", "silent") == true);
    runner.test("isAnagram(\"Hello\", \"hello\")", isAnagram("Hello", "hello") == true);
    runner.test("isAnagram(\"Debit Card\", \"Bad Credit\")", isAnagram("Debit Card", "Bad Credit") == true);
    runner.test("isAnagram(\"hello\", \"world\")", isAnagram("hello", "world") == false);
    runner.test("isAnagram(\"\", \"\")", isAnagram("", "") == true);
    runner.test("isAnagram(\"a\", \"a\")", isAnagram("a", "a") == true);
    runner.test("isAnagram(\"ab\", \"ba\")", isAnagram("ab", "ba") == true);
    runner.test("isAnagram(\"aab\", \"abb\")", isAnagram("aab", "abb") == false);
    runner.test("isAnagram(\"a\", \"b\")", isAnagram("a", "b") == false);
    runner.test("isAnagram(\"rat\", \"car\")", isAnagram("rat", "car") == false);
    runner.test("isAnagram(\"anagram\", \"nagaram\")", isAnagram("anagram", "nagaram") == true);
    runner.test("isAnagram(\"A gentleman\", \"Elegant man\")", isAnagram("A gentleman", "Elegant man") == true);

    std::cout << std::endl;

    // ============================================================
    // TODO 4: findMissingNumber Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 4: findMissingNumber ---" << RESET << std::endl;

    runner.assertEquals("findMissingNumber({3,0,1})", 2, findMissingNumber({3, 0, 1}));
    runner.assertEquals("findMissingNumber({0,1})", 2, findMissingNumber({0, 1}));
    runner.assertEquals("findMissingNumber({9,6,4,2,3,5,7,0,1})", 8, findMissingNumber({9, 6, 4, 2, 3, 5, 7, 0, 1}));
    runner.assertEquals("findMissingNumber({0})", 1, findMissingNumber({0}));
    runner.assertEquals("findMissingNumber({})", 0, findMissingNumber({}));
    runner.assertEquals("findMissingNumber({1})", 0, findMissingNumber({1}));
    runner.assertEquals("findMissingNumber({0,1,2,3,5})", 4, findMissingNumber({0, 1, 2, 3, 5}));
    runner.assertEquals("findMissingNumber({1,2})", 0, findMissingNumber({1, 2}));

    std::cout << std::endl;

    // ============================================================
    // TODO 5: validateBrackets Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 5: validateBrackets ---" << RESET << std::endl;

    runner.test("validateBrackets(\"()\")", validateBrackets("()") == true);
    runner.test("validateBrackets(\"()[]{}\")", validateBrackets("()[]{}") == true);
    runner.test("validateBrackets(\"([])\")", validateBrackets("([])") == true);
    runner.test("validateBrackets(\"([)]\")", validateBrackets("([)]") == false);
    runner.test("validateBrackets(\"(((\")", validateBrackets("(((") == false);
    runner.test("validateBrackets(\"\")", validateBrackets("") == true);
    runner.test("validateBrackets(\"hello\")", validateBrackets("hello") == true);
    runner.test("validateBrackets(\"{[()]}\")", validateBrackets("{[()]}") == true);
    runner.test("validateBrackets(\"([{}])\")", validateBrackets("([{}])") == true);
    runner.test("validateBrackets(\"[(])\")", validateBrackets("[(])") == false);
    runner.test("validateBrackets(\")\")", validateBrackets(")") == false);
    runner.test("validateBrackets(\"(\")", validateBrackets("(") == false);
    runner.test("validateBrackets(\"{[}]\")", validateBrackets("{[}]") == false);
    runner.test("validateBrackets(\"a(b)c[d]e{f}g\")", validateBrackets("a(b)c[d]e{f}g") == true);
    runner.test("validateBrackets(\")))\")", validateBrackets(")))") == false);

    std::cout << std::endl;

    runner.summary();
    return 0;
}
