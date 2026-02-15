#define TESTING
#include "Project.cpp"

#include <iostream>
#include <string>
#include <cmath>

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

    void assertDoubleEquals(const std::string& name, double expected, double actual, double tolerance = 0.01) {
        if (std::abs(expected - actual) < tolerance) {
            test(name, true);
        } else {
            std::cout << RED << "[FAIL]" << RESET << " " << name << std::endl;
            std::cout << "       Expected: " << expected << std::endl;
            std::cout << "       Got:      " << actual << std::endl;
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
            std::cout << GREEN << "*** All tests passed! Project 1 Complete! ***" << RESET << std::endl;
            std::cout << CYAN << "\nCongratulations on completing Phase 1!" << RESET << std::endl;
            std::cout << "Next up: Phase 2 - Memory & Pointers" << std::endl;
        } else {
            std::cout << RED << "\nFailed tests:" << RESET << std::endl;
            for (const auto& f : failures) {
                std::cout << "  - " << f << std::endl;
            }
            std::cout << YELLOW << "\nTip: Implement functions one at a time!" << RESET << std::endl;
        }
    }
};

int main() {
    TestRunner runner;

    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << CYAN << "  Project 1: Text Analyzer" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ===== PART A: BASIC COUNTING =====
    std::cout << YELLOW << "=== PART A: Basic Counting ===" << RESET << std::endl;

    // TODO 1: countWords
    std::cout << YELLOW << "\n--- TODO 1: countWords ---" << RESET << std::endl;
    runner.assertEquals("countWords(\"Hello World\") = 2", 2, countWords("Hello World"));
    runner.assertEquals("countWords(\"Hello  World\") = 2 (double space)", 2, countWords("Hello  World"));
    runner.assertEquals("countWords(\"  Hello  \") = 1 (leading/trailing)", 1, countWords("  Hello  "));
    runner.assertEquals("countWords(\"\") = 0 (empty)", 0, countWords(""));
    runner.assertEquals("countWords(\"   \") = 0 (only spaces)", 0, countWords("   "));
    runner.assertEquals("countWords(\"one two three four\") = 4", 4, countWords("one two three four"));
    runner.assertEquals("countWords(\"SingleWord\") = 1", 1, countWords("SingleWord"));

    // TODO 2: countSentences
    std::cout << YELLOW << "\n--- TODO 2: countSentences ---" << RESET << std::endl;
    runner.assertEquals("countSentences(\"Hello. World!\") = 2", 2, countSentences("Hello. World!"));
    runner.assertEquals("countSentences(\"What? Really!\") = 2", 2, countSentences("What? Really!"));
    runner.assertEquals("countSentences(\"Hello World\") = 0", 0, countSentences("Hello World"));
    runner.assertEquals("countSentences(\"...\") = 3", 3, countSentences("..."));
    runner.assertEquals("countSentences(\"\") = 0", 0, countSentences(""));
    runner.assertEquals("countSentences(\"One. Two! Three?\") = 3", 3, countSentences("One. Two! Three?"));

    // TODO 3: countVowels
    std::cout << YELLOW << "\n--- TODO 3: countVowels ---" << RESET << std::endl;
    runner.assertEquals("countVowels(\"Hello\") = 2", 2, countVowels("Hello"));
    runner.assertEquals("countVowels(\"AEIOU\") = 5", 5, countVowels("AEIOU"));
    runner.assertEquals("countVowels(\"aeiou\") = 5", 5, countVowels("aeiou"));
    runner.assertEquals("countVowels(\"xyz\") = 0", 0, countVowels("xyz"));
    runner.assertEquals("countVowels(\"\") = 0", 0, countVowels(""));
    runner.assertEquals("countVowels(\"Hello World\") = 3", 3, countVowels("Hello World"));

    // TODO 4: countConsonants
    std::cout << YELLOW << "\n--- TODO 4: countConsonants ---" << RESET << std::endl;
    runner.assertEquals("countConsonants(\"Hello\") = 3", 3, countConsonants("Hello"));
    runner.assertEquals("countConsonants(\"AEIOU\") = 0", 0, countConsonants("AEIOU"));
    runner.assertEquals("countConsonants(\"xyz\") = 3", 3, countConsonants("xyz"));
    runner.assertEquals("countConsonants(\"\") = 0", 0, countConsonants(""));
    runner.assertEquals("countConsonants(\"Hello World!\") = 7", 7, countConsonants("Hello World!"));
    runner.assertEquals("countConsonants(\"123\") = 0", 0, countConsonants("123"));

    // ===== PART B: ANALYSIS =====
    std::cout << YELLOW << "\n=== PART B: Analysis ===" << RESET << std::endl;

    // TODO 5: averageWordLength
    std::cout << YELLOW << "\n--- TODO 5: averageWordLength ---" << RESET << std::endl;
    runner.assertDoubleEquals("averageWordLength(\"Hello World\") = 5.0", 5.0, averageWordLength("Hello World"));
    runner.assertDoubleEquals("averageWordLength(\"I am here\") = 2.33", 2.33, averageWordLength("I am here"));
    runner.assertDoubleEquals("averageWordLength(\"Hi\") = 2.0", 2.0, averageWordLength("Hi"));
    runner.assertDoubleEquals("averageWordLength(\"\") = 0.0", 0.0, averageWordLength(""));
    runner.assertDoubleEquals("averageWordLength(\"   \") = 0.0", 0.0, averageWordLength("   "));

    // TODO 6: percentageUppercase
    std::cout << YELLOW << "\n--- TODO 6: percentageUppercase ---" << RESET << std::endl;
    runner.assertDoubleEquals("percentageUppercase(\"Hello\") = 20.0", 20.0, percentageUppercase("Hello"));
    runner.assertDoubleEquals("percentageUppercase(\"HELLO\") = 100.0", 100.0, percentageUppercase("HELLO"));
    runner.assertDoubleEquals("percentageUppercase(\"hello\") = 0.0", 0.0, percentageUppercase("hello"));
    runner.assertDoubleEquals("percentageUppercase(\"HeLLo\") = 60.0", 60.0, percentageUppercase("HeLLo"));
    runner.assertDoubleEquals("percentageUppercase(\"123\") = 0.0 (no letters)", 0.0, percentageUppercase("123"));
    runner.assertDoubleEquals("percentageUppercase(\"\") = 0.0", 0.0, percentageUppercase(""));

    // TODO 7: longestWord
    std::cout << YELLOW << "\n--- TODO 7: longestWord ---" << RESET << std::endl;
    runner.assertEquals<std::string>("longestWord(\"Hello World\") = \"Hello\"", "Hello", longestWord("Hello World"));
    runner.assertEquals<std::string>("longestWord(\"I am extraordinary\") = \"extraordinary\"", "extraordinary", longestWord("I am extraordinary"));
    runner.assertEquals<std::string>("longestWord(\"\") = \"\"", "", longestWord(""));
    runner.assertEquals<std::string>("longestWord(\"   \") = \"\"", "", longestWord("   "));
    runner.assertEquals<std::string>("longestWord(\"a bb ccc\") = \"ccc\"", "ccc", longestWord("a bb ccc"));

    // TODO 8: mostFrequentChar
    std::cout << YELLOW << "\n--- TODO 8: mostFrequentChar ---" << RESET << std::endl;
    runner.assertEquals("mostFrequentChar(\"hello\") = 'l'", 'l', mostFrequentChar("hello"));
    runner.assertEquals("mostFrequentChar(\"aabb\") = 'a' (tie, first wins)", 'a', mostFrequentChar("aabb"));
    runner.assertEquals("mostFrequentChar(\"Hello World\") = 'l'", 'l', mostFrequentChar("Hello World"));
    runner.assertEquals("mostFrequentChar(\"\") = '\\0'", '\0', mostFrequentChar(""));
    runner.assertEquals("mostFrequentChar(\"   \") = '\\0' (only spaces)", '\0', mostFrequentChar("   "));
    runner.assertEquals("mostFrequentChar(\"abcabc\") = 'a'", 'a', mostFrequentChar("abcabc"));

    // ===== PART C: TRANSFORMATIONS =====
    std::cout << YELLOW << "\n=== PART C: Transformations ===" << RESET << std::endl;

    // TODO 9: reverseWords
    std::cout << YELLOW << "\n--- TODO 9: reverseWords ---" << RESET << std::endl;
    runner.assertEquals<std::string>("reverseWords(\"Hello World\") = \"World Hello\"", "World Hello", reverseWords("Hello World"));
    runner.assertEquals<std::string>("reverseWords(\"one two three\") = \"three two one\"", "three two one", reverseWords("one two three"));
    runner.assertEquals<std::string>("reverseWords(\"Hello\") = \"Hello\"", "Hello", reverseWords("Hello"));
    runner.assertEquals<std::string>("reverseWords(\"\") = \"\"", "", reverseWords(""));
    runner.assertEquals<std::string>("reverseWords(\"  Hello   World  \") = \"World Hello\"", "World Hello", reverseWords("  Hello   World  "));

    // TODO 10: removeExtraSpaces
    std::cout << YELLOW << "\n--- TODO 10: removeExtraSpaces ---" << RESET << std::endl;
    runner.assertEquals<std::string>("removeExtraSpaces(\"  Hello   World  \") = \"Hello World\"", "Hello World", removeExtraSpaces("  Hello   World  "));
    runner.assertEquals<std::string>("removeExtraSpaces(\"Hello World\") = \"Hello World\"", "Hello World", removeExtraSpaces("Hello World"));
    runner.assertEquals<std::string>("removeExtraSpaces(\"   \") = \"\"", "", removeExtraSpaces("   "));
    runner.assertEquals<std::string>("removeExtraSpaces(\"\") = \"\"", "", removeExtraSpaces(""));
    runner.assertEquals<std::string>("removeExtraSpaces(\"a  b  c\") = \"a b c\"", "a b c", removeExtraSpaces("a  b  c"));

    // TODO 11: titleCase
    std::cout << YELLOW << "\n--- TODO 11: titleCase ---" << RESET << std::endl;
    runner.assertEquals<std::string>("titleCase(\"hello world\") = \"Hello World\"", "Hello World", titleCase("hello world"));
    runner.assertEquals<std::string>("titleCase(\"HELLO WORLD\") = \"Hello World\"", "Hello World", titleCase("HELLO WORLD"));
    runner.assertEquals<std::string>("titleCase(\"hELLo wORLd\") = \"Hello World\"", "Hello World", titleCase("hELLo wORLd"));
    runner.assertEquals<std::string>("titleCase(\"\") = \"\"", "", titleCase(""));
    runner.assertEquals<std::string>("titleCase(\"a\") = \"A\"", "A", titleCase("a"));

    // ===== PART D: REPORT =====
    std::cout << YELLOW << "\n=== PART D: Report ===" << RESET << std::endl;

    // TODO 12: generateReport
    std::cout << YELLOW << "\n--- TODO 12: generateReport ---" << RESET << std::endl;
    std::string testText = "Hello World. How are you?";
    std::string report = generateReport(testText);

    // Check that report contains expected elements
    runner.test("generateReport contains header", report.find("=== Text Analysis Report ===") != std::string::npos);
    runner.test("generateReport contains Characters: 25", report.find("Characters: 25") != std::string::npos);
    runner.test("generateReport contains Words: 5", report.find("Words: 5") != std::string::npos);
    runner.test("generateReport contains Sentences: 2", report.find("Sentences: 2") != std::string::npos);
    runner.test("generateReport contains Vowels: 7", report.find("Vowels: 7") != std::string::npos);
    runner.test("generateReport contains Consonants: 10", report.find("Consonants: 10") != std::string::npos);
    runner.test("generateReport contains Average Word Length", report.find("Average Word Length:") != std::string::npos);
    runner.test("generateReport contains Uppercase percentage", report.find("Uppercase:") != std::string::npos);
    runner.test("generateReport contains Longest Word: Hello", report.find("Longest Word: Hello") != std::string::npos);
    runner.test("generateReport contains Most Frequent", report.find("Most Frequent:") != std::string::npos);
    runner.test("generateReport contains footer", report.find("================================") != std::string::npos);

    runner.summary();
    return 0;
}
