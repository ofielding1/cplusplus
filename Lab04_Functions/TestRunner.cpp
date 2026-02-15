#define TESTING  // This prevents Lab.cpp's main() from compiling
#include "Lab.cpp"

#include <iostream>
#include <string>
#include <vector>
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

    void assertDoubleEquals(const std::string& name, double expected, double actual, double tolerance = 0.001) {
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
            std::cout << GREEN << "*** All tests passed! Great job! ***" << RESET << std::endl;
            std::cout << CYAN << "\nYou've completed Lab 4!" << RESET << std::endl;
            std::cout << "Next: Move on to Lab 5 (Arrays & Strings)" << std::endl;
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
    std::cout << CYAN << "  Lab 4: Functions & Overloading" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ===== TODO 1: square =====
    std::cout << YELLOW << "--- TODO 1: square ---" << RESET << std::endl;
    runner.assertEquals("square(5) returns 25", 25, square(5));
    runner.assertEquals("square(0) returns 0", 0, square(0));
    runner.assertEquals("square(12) returns 144", 144, square(12));
    runner.assertEquals("square(-3) returns 9", 9, square(-3));

    // ===== TODO 2: calculateArea =====
    std::cout << YELLOW << "\n--- TODO 2: calculateArea ---" << RESET << std::endl;
    runner.assertDoubleEquals("calculateArea(4.0, 5.0) returns 20.0", 20.0, calculateArea(4.0, 5.0));
    runner.assertDoubleEquals("calculateArea(3.5, 2.0) returns 7.0", 7.0, calculateArea(3.5, 2.0));
    runner.assertDoubleEquals("calculateArea(10.0, 10.0) returns 100.0", 100.0, calculateArea(10.0, 10.0));

    // ===== TODO 3: greet =====
    std::cout << YELLOW << "\n--- TODO 3: greet ---" << RESET << std::endl;
    runner.assertEquals("greet() returns \"Hello, World!\"", std::string("Hello, World!"), greet());
    runner.assertEquals("greet(\"Alice\") returns \"Hello, Alice!\"", std::string("Hello, Alice!"), greet("Alice"));
    runner.assertEquals("greet(\"Bob\") returns \"Hello, Bob!\"", std::string("Hello, Bob!"), greet("Bob"));

    // ===== TODO 4: add (two ints) =====
    std::cout << YELLOW << "\n--- TODO 4: add (two ints) ---" << RESET << std::endl;
    runner.assertEquals("add(2, 3) returns 5", 5, add(2, 3));
    runner.assertEquals("add(0, 0) returns 0", 0, add(0, 0));
    runner.assertEquals("add(-5, 10) returns 5", 5, add(-5, 10));

    // ===== TODO 5: add (three ints) =====
    std::cout << YELLOW << "\n--- TODO 5: add (three ints) ---" << RESET << std::endl;
    runner.assertEquals("add(1, 2, 3) returns 6", 6, add(1, 2, 3));
    runner.assertEquals("add(10, 20, 30) returns 60", 60, add(10, 20, 30));
    runner.assertEquals("add(-1, 0, 1) returns 0", 0, add(-1, 0, 1));

    // ===== TODO 6: add (two doubles) =====
    std::cout << YELLOW << "\n--- TODO 6: add (two doubles) ---" << RESET << std::endl;
    runner.assertDoubleEquals("add(1.5, 2.5) returns 4.0", 4.0, add(1.5, 2.5));
    runner.assertDoubleEquals("add(0.1, 0.2) returns 0.3", 0.3, add(0.1, 0.2));

    // ===== TODO 7: doubleValue =====
    std::cout << YELLOW << "\n--- TODO 7: doubleValue ---" << RESET << std::endl;
    int val1 = 5;
    doubleValue(val1);
    runner.assertEquals("doubleValue(5) -> 10", 10, val1);

    int val2 = 0;
    doubleValue(val2);
    runner.assertEquals("doubleValue(0) -> 0", 0, val2);

    int val3 = -7;
    doubleValue(val3);
    runner.assertEquals("doubleValue(-7) -> -14", -14, val3);

    // ===== TODO 8: swapValues =====
    std::cout << YELLOW << "\n--- TODO 8: swapValues ---" << RESET << std::endl;
    int x1 = 10, y1 = 20;
    swapValues(x1, y1);
    runner.assertEquals("swapValues(10, 20) -> x becomes 20", 20, x1);
    runner.assertEquals("swapValues(10, 20) -> y becomes 10", 10, y1);

    int x2 = -5, y2 = 5;
    swapValues(x2, y2);
    runner.assertEquals("swapValues(-5, 5) -> x becomes 5", 5, x2);
    runner.assertEquals("swapValues(-5, 5) -> y becomes -5", -5, y2);

    // ===== TODO 9: getLength =====
    std::cout << YELLOW << "\n--- TODO 9: getLength ---" << RESET << std::endl;
    runner.assertEquals("getLength(\"Hello\") returns 5", 5, getLength("Hello"));
    runner.assertEquals("getLength(\"\") returns 0", 0, getLength(""));
    runner.assertEquals("getLength(\"C++ is fun!\") returns 11", 11, getLength("C++ is fun!"));

    // ===== TODO 10: getMinMax =====
    std::cout << YELLOW << "\n--- TODO 10: getMinMax ---" << RESET << std::endl;
    std::vector<int> nums1 = {3, 7, 1, 9, 4, 6};
    int min1, max1;
    getMinMax(nums1, min1, max1);
    runner.assertEquals("getMinMax({3,7,1,9,4,6}) min = 1", 1, min1);
    runner.assertEquals("getMinMax({3,7,1,9,4,6}) max = 9", 9, max1);

    std::vector<int> nums2 = {5};
    int min2, max2;
    getMinMax(nums2, min2, max2);
    runner.assertEquals("getMinMax({5}) min = 5", 5, min2);
    runner.assertEquals("getMinMax({5}) max = 5", 5, max2);

    std::vector<int> nums3 = {-10, -5, -20, -1};
    int min3, max3;
    getMinMax(nums3, min3, max3);
    runner.assertEquals("getMinMax({-10,-5,-20,-1}) min = -20", -20, min3);
    runner.assertEquals("getMinMax({-10,-5,-20,-1}) max = -1", -1, max3);

    runner.summary();
    return 0;
}
