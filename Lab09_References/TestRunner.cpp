#include <iostream>
#include <string>
#include <vector>
#include <cmath>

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

    void assertDoubleEquals(const std::string& name, double expected, double actual, double tolerance = 0.001) {
        if (std::abs(expected - actual) < tolerance) {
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
    std::cout << CYAN << "  Lab 9: References - Tests" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ============================================================
    // TODO 1: tripleValue Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 1: tripleValue ---" << RESET << std::endl;

    int tv1 = 5;
    tripleValue(tv1);
    runner.assertEquals("tripleValue(5) = 15", 15, tv1);

    int tv2 = 0;
    tripleValue(tv2);
    runner.assertEquals("tripleValue(0) = 0", 0, tv2);

    int tv3 = -3;
    tripleValue(tv3);
    runner.assertEquals("tripleValue(-3) = -9", -9, tv3);

    int tv4 = 1;
    tripleValue(tv4);
    runner.assertEquals("tripleValue(1) = 3", 3, tv4);

    int tv5 = 100;
    tripleValue(tv5);
    runner.assertEquals("tripleValue(100) = 300", 300, tv5);

    std::cout << std::endl;

    // ============================================================
    // TODO 2: swapValues Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 2: swapValues ---" << RESET << std::endl;

    int swa1 = 10, swb1 = 20;
    swapValues(swa1, swb1);
    runner.assertEquals("swap(10,20) -> a=20", 20, swa1);
    runner.assertEquals("swap(10,20) -> b=10", 10, swb1);

    int swa2 = -1, swb2 = 100;
    swapValues(swa2, swb2);
    runner.assertEquals("swap(-1,100) -> a=100", 100, swa2);
    runner.assertEquals("swap(-1,100) -> b=-1", -1, swb2);

    int swa3 = 5, swb3 = 5;
    swapValues(swa3, swb3);
    runner.assertEquals("swap(5,5) -> a=5", 5, swa3);
    runner.assertEquals("swap(5,5) -> b=5", 5, swb3);

    int swa4 = 0, swb4 = 0;
    swapValues(swa4, swb4);
    runner.assertEquals("swap(0,0) -> a=0", 0, swa4);
    runner.assertEquals("swap(0,0) -> b=0", 0, swb4);

    std::cout << std::endl;

    // ============================================================
    // TODO 3: clampValue Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 3: clampValue ---" << RESET << std::endl;

    int cv1 = 15;
    clampValue(cv1, 0, 10);
    runner.assertEquals("clamp(15, 0, 10) = 10 (above max)", 10, cv1);

    int cv2 = -5;
    clampValue(cv2, 0, 10);
    runner.assertEquals("clamp(-5, 0, 10) = 0 (below min)", 0, cv2);

    int cv3 = 5;
    clampValue(cv3, 0, 10);
    runner.assertEquals("clamp(5, 0, 10) = 5 (in range)", 5, cv3);

    int cv4 = 0;
    clampValue(cv4, 0, 10);
    runner.assertEquals("clamp(0, 0, 10) = 0 (at min boundary)", 0, cv4);

    int cv5 = 10;
    clampValue(cv5, 0, 10);
    runner.assertEquals("clamp(10, 0, 10) = 10 (at max boundary)", 10, cv5);

    int cv6 = -100;
    clampValue(cv6, -50, 50);
    runner.assertEquals("clamp(-100, -50, 50) = -50", -50, cv6);

    int cv7 = 200;
    clampValue(cv7, -50, 50);
    runner.assertEquals("clamp(200, -50, 50) = 50", 50, cv7);

    std::cout << std::endl;

    // ============================================================
    // TODO 4: splitIntoParts Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 4: splitIntoParts ---" << RESET << std::endl;

    int q1, r1;
    bool ok1 = splitIntoParts(17, 5, q1, r1);
    runner.test("splitIntoParts(17,5) returns true", ok1);
    runner.assertEquals("17 / 5 quotient = 3", 3, q1);
    runner.assertEquals("17 / 5 remainder = 2", 2, r1);

    int q2, r2;
    bool ok2 = splitIntoParts(10, 3, q2, r2);
    runner.test("splitIntoParts(10,3) returns true", ok2);
    runner.assertEquals("10 / 3 quotient = 3", 3, q2);
    runner.assertEquals("10 / 3 remainder = 1", 1, r2);

    int q3 = 99, r3 = 99;
    bool ok3 = splitIntoParts(10, 0, q3, r3);
    runner.test("splitIntoParts(10,0) returns false", !ok3);
    runner.assertEquals("div by 0: quotient unchanged", 99, q3);
    runner.assertEquals("div by 0: remainder unchanged", 99, r3);

    int q4, r4;
    bool ok4 = splitIntoParts(0, 5, q4, r4);
    runner.test("splitIntoParts(0,5) returns true", ok4);
    runner.assertEquals("0 / 5 quotient = 0", 0, q4);
    runner.assertEquals("0 / 5 remainder = 0", 0, r4);

    int q5, r5;
    bool ok5 = splitIntoParts(100, 10, q5, r5);
    runner.assertEquals("100 / 10 quotient = 10", 10, q5);
    runner.assertEquals("100 / 10 remainder = 0", 0, r5);

    std::cout << std::endl;

    // ============================================================
    // TODO 5: findLargest Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 5: findLargest ---" << RESET << std::endl;

    std::vector<int> fl1 = {3, 7, 2, 9, 4};
    int& ref1 = findLargest(fl1);
    runner.assertEquals("findLargest {3,7,2,9,4} = 9", 9, ref1);
    runner.test("findLargest returns ref to element", &ref1 == &fl1[3]);

    // Modify through reference
    ref1 = 0;
    runner.assertEquals("modify through ref changes vector", 0, fl1[3]);

    std::vector<int> fl2 = {42};
    int& ref2 = findLargest(fl2);
    runner.assertEquals("findLargest {42} = 42", 42, ref2);

    std::vector<int> fl3 = {1, 2, 3, 4, 5};
    int& ref3 = findLargest(fl3);
    runner.assertEquals("findLargest {1,2,3,4,5} = 5 (last)", 5, ref3);
    runner.test("findLargest points to last element", &ref3 == &fl3[4]);

    std::vector<int> fl4 = {5, 4, 3, 2, 1};
    int& ref4 = findLargest(fl4);
    runner.assertEquals("findLargest {5,4,3,2,1} = 5 (first)", 5, ref4);
    runner.test("findLargest points to first element", &ref4 == &fl4[0]);

    std::vector<int> fl5 = {-10, -5, -20, -1};
    int& ref5 = findLargest(fl5);
    runner.assertEquals("findLargest {-10,-5,-20,-1} = -1", -1, ref5);

    std::cout << std::endl;

    // ============================================================
    // TODO 6: normalizeToSum Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 6: normalizeToSum ---" << RESET << std::endl;

    std::vector<double> nv1 = {2.0, 3.0, 5.0};
    normalizeToSum(nv1);
    runner.assertDoubleEquals("normalize {2,3,5}[0] = 0.2", 0.2, nv1[0]);
    runner.assertDoubleEquals("normalize {2,3,5}[1] = 0.3", 0.3, nv1[1]);
    runner.assertDoubleEquals("normalize {2,3,5}[2] = 0.5", 0.5, nv1[2]);

    std::vector<double> nv2 = {1.0, 1.0, 1.0, 1.0};
    normalizeToSum(nv2);
    runner.assertDoubleEquals("normalize {1,1,1,1}[0] = 0.25", 0.25, nv2[0]);
    runner.assertDoubleEquals("normalize {1,1,1,1}[3] = 0.25", 0.25, nv2[3]);

    std::vector<double> nv3 = {0.0, 0.0};
    normalizeToSum(nv3);
    runner.assertDoubleEquals("normalize {0,0} unchanged[0]", 0.0, nv3[0]);
    runner.assertDoubleEquals("normalize {0,0} unchanged[1]", 0.0, nv3[1]);

    std::vector<double> nv4 = {};
    normalizeToSum(nv4);
    runner.test("normalize {} empty stays empty", nv4.empty());

    std::vector<double> nv5 = {10.0};
    normalizeToSum(nv5);
    runner.assertDoubleEquals("normalize {10}[0] = 1.0", 1.0, nv5[0]);

    std::cout << std::endl;

    runner.summary();
    return 0;
}
