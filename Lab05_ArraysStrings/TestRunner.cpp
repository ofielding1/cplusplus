#define TESTING  // This prevents Lab.cpp's main() from compiling
#include "Lab.cpp"

#include <iostream>
#include <string>
#include <vector>
#include <array>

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

    void assertVectorEquals(const std::string& name, const std::vector<int>& expected, const std::vector<int>& actual) {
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
            std::cout << CYAN << "\nYou've completed Lab 5 and Phase 1!" << RESET << std::endl;
            std::cout << "Next: Project 1 - put your skills to the test!" << std::endl;
        } else {
            std::cout << RED << "\nFailed tests:" << RESET << std::endl;
            for (const auto& f : failures) {
                std::cout << "  - " << f << std::endl;
            }
            std::cout << YELLOW << "\nTip: Write the TODO functions in Lab.cpp!" << RESET << std::endl;
        }
    }
};

int main() {
    TestRunner runner;

    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << CYAN << "  Lab 5: Arrays & Strings" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ===== TODO 1: sumArray =====
    std::cout << YELLOW << "--- TODO 1: sumArray ---" << RESET << std::endl;
    int arr1[] = {1, 2, 3, 4, 5};
    runner.assertEquals("sumArray({1,2,3,4,5}, 5) returns 15", 15, sumArray(arr1, 5));

    int arr2[] = {10, 20, 30};
    runner.assertEquals("sumArray({10,20,30}, 3) returns 60", 60, sumArray(arr2, 3));

    int arr3[] = {-5, 5};
    runner.assertEquals("sumArray({-5,5}, 2) returns 0", 0, sumArray(arr3, 2));

    // ===== TODO 2: getFirst =====
    std::cout << YELLOW << "\n--- TODO 2: getFirst ---" << RESET << std::endl;
    std::array<int, 5> stdArr1 = {10, 20, 30, 40, 50};
    runner.assertEquals("getFirst({10,20,30,40,50}) returns 10", 10, getFirst(stdArr1));

    std::array<int, 5> stdArr2 = {99, 1, 2, 3, 4};
    runner.assertEquals("getFirst({99,1,2,3,4}) returns 99", 99, getFirst(stdArr2));

    // ===== TODO 3: countChar =====
    std::cout << YELLOW << "\n--- TODO 3: countChar ---" << RESET << std::endl;
    runner.assertEquals("countChar(\"hello world\", 'l') returns 3", 3, countChar("hello world", 'l'));
    runner.assertEquals("countChar(\"hello world\", 'o') returns 2", 2, countChar("hello world", 'o'));
    runner.assertEquals("countChar(\"hello world\", 'z') returns 0", 0, countChar("hello world", 'z'));

    // ===== TODO 4: getStringLength =====
    std::cout << YELLOW << "\n--- TODO 4: getStringLength ---" << RESET << std::endl;
    runner.assertEquals("getStringLength(\"Hello\") returns 5", 5, getStringLength("Hello"));
    runner.assertEquals("getStringLength(\"\") returns 0", 0, getStringLength(""));
    runner.assertEquals("getStringLength(\"C++ is awesome!\") returns 15", 15, getStringLength("C++ is awesome!"));

    // ===== TODO 5: concatenate =====
    std::cout << YELLOW << "\n--- TODO 5: concatenate ---" << RESET << std::endl;
    runner.assertEquals("concatenate(\"Hello\", \"World\") returns \"Hello World\"",
                        std::string("Hello World"), concatenate("Hello", "World"));
    runner.assertEquals("concatenate(\"C++\", \"Rocks\") returns \"C++ Rocks\"",
                        std::string("C++ Rocks"), concatenate("C++", "Rocks"));

    // ===== TODO 6: getSubstring =====
    std::cout << YELLOW << "\n--- TODO 6: getSubstring ---" << RESET << std::endl;
    runner.assertEquals("getSubstring(\"Hello World\", 0, 5) returns \"Hello\"",
                        std::string("Hello"), getSubstring("Hello World", 0, 5));
    runner.assertEquals("getSubstring(\"Hello World\", 6, 5) returns \"World\"",
                        std::string("World"), getSubstring("Hello World", 6, 5));
    runner.assertEquals("getSubstring(\"ABCDEF\", 2, 3) returns \"CDE\"",
                        std::string("CDE"), getSubstring("ABCDEF", 2, 3));

    // ===== TODO 7: findPosition =====
    std::cout << YELLOW << "\n--- TODO 7: findPosition ---" << RESET << std::endl;
    runner.assertEquals("findPosition(\"Hello World\", \"World\") returns 6", 6, findPosition("Hello World", "World"));
    runner.assertEquals("findPosition(\"Hello World\", \"Hello\") returns 0", 0, findPosition("Hello World", "Hello"));
    runner.assertEquals("findPosition(\"Hello World\", \"xyz\") returns -1", -1, findPosition("Hello World", "xyz"));

    // ===== TODO 8: replaceFirst =====
    std::cout << YELLOW << "\n--- TODO 8: replaceFirst ---" << RESET << std::endl;
    runner.assertEquals("replaceFirst(\"Hello World\", \"World\", \"C++\") returns \"Hello C++\"",
                        std::string("Hello C++"), replaceFirst("Hello World", "World", "C++"));
    runner.assertEquals("replaceFirst(\"aaa\", \"a\", \"b\") returns \"baa\"",
                        std::string("baa"), replaceFirst("aaa", "a", "b"));
    runner.assertEquals("replaceFirst(\"Hello\", \"xyz\", \"abc\") returns \"Hello\"",
                        std::string("Hello"), replaceFirst("Hello", "xyz", "abc"));

    // ===== TODO 9: toUpperCase =====
    std::cout << YELLOW << "\n--- TODO 9: toUpperCase ---" << RESET << std::endl;
    runner.assertEquals("toUpperCase(\"Hello\") returns \"HELLO\"",
                        std::string("HELLO"), toUpperCase("Hello"));
    runner.assertEquals("toUpperCase(\"c++ is fun\") returns \"C++ IS FUN\"",
                        std::string("C++ IS FUN"), toUpperCase("c++ is fun"));
    runner.assertEquals("toUpperCase(\"ABC123\") returns \"ABC123\"",
                        std::string("ABC123"), toUpperCase("ABC123"));

    // ===== TODO 10: arrayToVector =====
    std::cout << YELLOW << "\n--- TODO 10: arrayToVector ---" << RESET << std::endl;
    int convArr1[] = {1, 2, 3};
    runner.assertVectorEquals("arrayToVector({1,2,3}, 3)", {1, 2, 3}, arrayToVector(convArr1, 3));

    int convArr2[] = {10, 20, 30, 40, 50};
    runner.assertVectorEquals("arrayToVector({10,20,30,40,50}, 5)", {10, 20, 30, 40, 50}, arrayToVector(convArr2, 5));

    runner.summary();
    return 0;
}
