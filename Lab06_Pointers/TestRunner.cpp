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
    std::cout << CYAN << "  Lab 6: Introduction to Pointers - Tests" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ============================================================
    // TODO 1: getValueAt Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 1: getValueAt ---" << RESET << std::endl;

    int v1 = 42;
    runner.assertEquals("getValueAt(&42)", 42, getValueAt(&v1));

    int v2 = -5;
    runner.assertEquals("getValueAt(&-5)", -5, getValueAt(&v2));

    int v3 = 0;
    runner.assertEquals("getValueAt(&0)", 0, getValueAt(&v3));

    int v4 = 2147483647;
    runner.assertEquals("getValueAt(INT_MAX)", 2147483647, getValueAt(&v4));

    std::cout << std::endl;

    // ============================================================
    // TODO 2: setValueAt Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 2: setValueAt ---" << RESET << std::endl;

    int s1 = 0;
    setValueAt(&s1, 99);
    runner.assertEquals("setValueAt to 99", 99, s1);

    int s2 = 100;
    setValueAt(&s2, -5);
    runner.assertEquals("setValueAt to -5", -5, s2);

    int s3 = 42;
    setValueAt(&s3, 42);
    runner.assertEquals("setValueAt same value", 42, s3);

    int s4 = 10;
    setValueAt(&s4, 0);
    runner.assertEquals("setValueAt to 0", 0, s4);

    std::cout << std::endl;

    // ============================================================
    // TODO 3: swapViaPointers Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 3: swapViaPointers ---" << RESET << std::endl;

    int sw1a = 10, sw1b = 20;
    swapViaPointers(&sw1a, &sw1b);
    runner.assertEquals("swap(10,20) -> a=20", 20, sw1a);
    runner.assertEquals("swap(10,20) -> b=10", 10, sw1b);

    int sw2a = -1, sw2b = 100;
    swapViaPointers(&sw2a, &sw2b);
    runner.assertEquals("swap(-1,100) -> a=100", 100, sw2a);
    runner.assertEquals("swap(-1,100) -> b=-1", -1, sw2b);

    int sw3a = 5, sw3b = 5;
    swapViaPointers(&sw3a, &sw3b);
    runner.assertEquals("swap(5,5) -> a=5 (same)", 5, sw3a);
    runner.assertEquals("swap(5,5) -> b=5 (same)", 5, sw3b);

    int sw4a = 0, sw4b = 0;
    swapViaPointers(&sw4a, &sw4b);
    runner.assertEquals("swap(0,0) -> a=0", 0, sw4a);
    runner.assertEquals("swap(0,0) -> b=0", 0, sw4b);

    std::cout << std::endl;

    // ============================================================
    // TODO 4: findLarger Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 4: findLarger ---" << RESET << std::endl;

    int fl1a = 10, fl1b = 20;
    int* fl1result = findLarger(&fl1a, &fl1b);
    runner.test("findLarger(10,20) points to 20", fl1result == &fl1b);
    runner.assertEquals("findLarger(10,20) value is 20", 20, *fl1result);

    int fl2a = 50, fl2b = 30;
    int* fl2result = findLarger(&fl2a, &fl2b);
    runner.test("findLarger(50,30) points to first", fl2result == &fl2a);
    runner.assertEquals("findLarger(50,30) value is 50", 50, *fl2result);

    int fl3a = 7, fl3b = 7;
    int* fl3result = findLarger(&fl3a, &fl3b);
    runner.test("findLarger(7,7) returns first when equal", fl3result == &fl3a);

    int fl4a = -10, fl4b = -5;
    int* fl4result = findLarger(&fl4a, &fl4b);
    runner.test("findLarger(-10,-5) points to -5", fl4result == &fl4b);
    runner.assertEquals("findLarger(-10,-5) value is -5", -5, *fl4result);

    std::cout << std::endl;

    // ============================================================
    // TODO 5: offsetValue Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 5: offsetValue ---" << RESET << std::endl;

    int o1 = 10;
    offsetValue(&o1, 5);
    runner.assertEquals("offsetValue(10, +5) = 15", 15, o1);

    int o2 = 100;
    offsetValue(&o2, -30);
    runner.assertEquals("offsetValue(100, -30) = 70", 70, o2);

    int o3 = 0;
    offsetValue(&o3, 0);
    runner.assertEquals("offsetValue(0, 0) = 0", 0, o3);

    int o4 = -5;
    offsetValue(&o4, 10);
    runner.assertEquals("offsetValue(-5, +10) = 5", 5, o4);

    int o5 = 50;
    offsetValue(&o5, -50);
    runner.assertEquals("offsetValue(50, -50) = 0", 0, o5);

    std::cout << std::endl;

    // ============================================================
    // TODO 6: safeRead Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 6: safeRead ---" << RESET << std::endl;

    int sr1 = 42;
    runner.assertEquals("safeRead valid ptr", 42, safeRead(&sr1, -1));

    runner.assertEquals("safeRead nullptr returns default -1", -1, safeRead(nullptr, -1));
    runner.assertEquals("safeRead nullptr returns default 0", 0, safeRead(nullptr, 0));
    runner.assertEquals("safeRead nullptr returns default 999", 999, safeRead(nullptr, 999));

    int sr2 = 0;
    runner.assertEquals("safeRead ptr to 0 (not null!)", 0, safeRead(&sr2, -1));

    int sr3 = -100;
    runner.assertEquals("safeRead ptr to -100", -100, safeRead(&sr3, 0));

    std::cout << std::endl;

    runner.summary();
    return 0;
}
