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
    std::cout << CYAN << "  Lab 10: Const Correctness - Tests" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ============================================================
    // TODO 1: sumVector Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 1: sumVector ---" << RESET << std::endl;

    runner.assertEquals("sumVector {1,2,3,4,5}", 15, sumVector({1, 2, 3, 4, 5}));
    runner.assertEquals("sumVector {10}", 10, sumVector({10}));
    runner.assertEquals("sumVector {}", 0, sumVector({}));
    runner.assertEquals("sumVector {-1,-2,-3}", -6, sumVector({-1, -2, -3}));
    runner.assertEquals("sumVector {0,0,0}", 0, sumVector({0, 0, 0}));
    runner.assertEquals("sumVector {100,-50,25}", 75, sumVector({100, -50, 25}));

    std::cout << std::endl;

    // ============================================================
    // TODO 2: findElement Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 2: findElement ---" << RESET << std::endl;

    int fe1[] = {10, 20, 30, 40, 50};
    const int* fep1 = findElement(fe1, 5, 30);
    runner.test("findElement 30 found", fep1 != nullptr);
    if (fep1) runner.assertEquals("findElement 30 value", 30, *fep1);
    runner.test("findElement 30 points to arr[2]", fep1 == &fe1[2]);

    const int* fep2 = findElement(fe1, 5, 10);
    runner.test("findElement 10 (first) found", fep2 == &fe1[0]);

    const int* fep3 = findElement(fe1, 5, 50);
    runner.test("findElement 50 (last) found", fep3 == &fe1[4]);

    const int* fep4 = findElement(fe1, 5, 99);
    runner.test("findElement 99 not found", fep4 == nullptr);

    const int* fep5 = findElement(fe1, 0, 10);
    runner.test("findElement empty array", fep5 == nullptr);

    int fe2[] = {5, 5, 5};
    const int* fep6 = findElement(fe2, 3, 5);
    runner.test("findElement returns first of duplicates", fep6 == &fe2[0]);

    std::cout << std::endl;

    // ============================================================
    // TODO 3: countMatches Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 3: countMatches ---" << RESET << std::endl;

    runner.assertEquals("count 2 in {1,2,3,2,1}", 2, countMatches({1, 2, 3, 2, 1}, 2));
    runner.assertEquals("count 5 in {5,5,5}", 3, countMatches({5, 5, 5}, 5));
    runner.assertEquals("count 4 in {1,2,3}", 0, countMatches({1, 2, 3}, 4));
    runner.assertEquals("count 1 in {}", 0, countMatches({}, 1));
    runner.assertEquals("count 42 in {42}", 1, countMatches({42}, 42));
    runner.assertEquals("count 0 in {0,1,0,1,0}", 3, countMatches({0, 1, 0, 1, 0}, 0));
    runner.assertEquals("count -1 in {-1,-1,1}", 2, countMatches({-1, -1, 1}, -1));

    std::cout << std::endl;

    // ============================================================
    // TODO 4: maxElement Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 4: maxElement ---" << RESET << std::endl;

    int me1[] = {3, 1, 4, 1, 5, 9};
    const int* mep1 = maxElement(me1, 6);
    runner.test("maxElement {3,1,4,1,5,9} not null", mep1 != nullptr);
    if (mep1) runner.assertEquals("maxElement {3,1,4,1,5,9} = 9", 9, *mep1);
    runner.test("maxElement points to arr[5]", mep1 == &me1[5]);

    int me2[] = {42};
    const int* mep2 = maxElement(me2, 1);
    runner.assertEquals("maxElement {42} = 42", 42, *mep2);

    int me3[] = {5, 4, 3, 2, 1};
    const int* mep3 = maxElement(me3, 5);
    runner.assertEquals("maxElement {5,4,3,2,1} = 5 (first)", 5, *mep3);
    runner.test("maxElement returns first element", mep3 == &me3[0]);

    int me4[] = {-10, -5, -20};
    const int* mep4 = maxElement(me4, 3);
    runner.assertEquals("maxElement {-10,-5,-20} = -5", -5, *mep4);

    const int* mep5 = maxElement(me1, 0);
    runner.test("maxElement empty returns nullptr", mep5 == nullptr);

    int me5[] = {7, 7, 7};
    const int* mep6 = maxElement(me5, 3);
    runner.assertEquals("maxElement {7,7,7} = 7", 7, *mep6);

    std::cout << std::endl;

    // ============================================================
    // TODO 5: compareArrays Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 5: compareArrays ---" << RESET << std::endl;

    int ca1[] = {1, 2, 3}, cb1[] = {1, 2, 3};
    runner.test("compareArrays {1,2,3} == {1,2,3}", compareArrays(ca1, cb1, 3));

    int ca2[] = {1, 2, 3}, cb2[] = {1, 2, 4};
    runner.test("compareArrays {1,2,3} != {1,2,4}", !compareArrays(ca2, cb2, 3));

    int ca3[] = {1}, cb3[] = {1};
    runner.test("compareArrays {1} == {1}", compareArrays(ca3, cb3, 1));

    int ca4[] = {1}, cb4[] = {2};
    runner.test("compareArrays {1} != {2}", !compareArrays(ca4, cb4, 1));

    runner.test("compareArrays empty == empty", compareArrays(ca1, cb1, 0));

    int ca5[] = {1, 2, 3, 4, 5}, cb5[] = {1, 2, 3, 4, 5};
    runner.test("compareArrays 5 elements equal", compareArrays(ca5, cb5, 5));

    int ca6[] = {1, 2, 3, 4, 5}, cb6[] = {1, 2, 3, 4, 6};
    runner.test("compareArrays differ at last element", !compareArrays(ca6, cb6, 5));

    int ca7[] = {0, 0, 0}, cb7[] = {0, 0, 0};
    runner.test("compareArrays all zeros", compareArrays(ca7, cb7, 3));

    std::cout << std::endl;

    // ============================================================
    // TODO 6: vectorToString Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 6: vectorToString ---" << RESET << std::endl;

    runner.assertEquals("vectorToString {1,2,3}", std::string("{1, 2, 3}"), vectorToString({1, 2, 3}));
    runner.assertEquals("vectorToString {42}", std::string("{42}"), vectorToString({42}));
    runner.assertEquals("vectorToString {}", std::string("{}"), vectorToString({}));
    runner.assertEquals("vectorToString {-1,0,1}", std::string("{-1, 0, 1}"), vectorToString({-1, 0, 1}));
    runner.assertEquals("vectorToString {10,20}", std::string("{10, 20}"), vectorToString({10, 20}));
    runner.assertEquals("vectorToString {0}", std::string("{0}"), vectorToString({0}));
    runner.assertEquals("vectorToString {100,-200,300}", std::string("{100, -200, 300}"), vectorToString({100, -200, 300}));

    std::cout << std::endl;

    runner.summary();
    return 0;
}
