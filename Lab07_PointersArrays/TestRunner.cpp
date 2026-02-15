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

    void assertArrayEquals(const std::string& name, const int* expected, const int* actual, int size) {
        bool equal = true;
        for (int i = 0; i < size; i++) {
            if (expected[i] != actual[i]) {
                equal = false;
                break;
            }
        }
        if (equal) {
            std::cout << GREEN << "[PASS]" << RESET << " " << name << std::endl;
            passed++;
        } else {
            std::cout << RED << "[FAIL]" << RESET << " " << name << std::endl;
            std::cout << "       Expected: {";
            for (int i = 0; i < size; i++) {
                std::cout << expected[i] << (i < size - 1 ? ", " : "");
            }
            std::cout << "}" << std::endl;
            std::cout << "       Got:      {";
            for (int i = 0; i < size; i++) {
                std::cout << actual[i] << (i < size - 1 ? ", " : "");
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
    std::cout << CYAN << "  Lab 7: Pointers & Arrays - Tests" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ============================================================
    // TODO 1: sumArray Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 1: sumArray ---" << RESET << std::endl;

    int sa1[] = {1, 2, 3, 4, 5};
    runner.assertEquals("sumArray {1,2,3,4,5}", 15, sumArray(sa1, 5));

    int sa2[] = {10};
    runner.assertEquals("sumArray {10}", 10, sumArray(sa2, 1));

    int sa3[] = {-1, -2, -3};
    runner.assertEquals("sumArray {-1,-2,-3}", -6, sumArray(sa3, 3));

    runner.assertEquals("sumArray empty (size 0)", 0, sumArray(sa1, 0));

    int sa4[] = {0, 0, 0};
    runner.assertEquals("sumArray {0,0,0}", 0, sumArray(sa4, 3));

    int sa5[] = {100, -50, 25, -25};
    runner.assertEquals("sumArray {100,-50,25,-25}", 50, sumArray(sa5, 4));

    std::cout << std::endl;

    // ============================================================
    // TODO 2: findInArray Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 2: findInArray ---" << RESET << std::endl;

    int fa1[] = {10, 20, 30, 40, 50};
    const int* found1 = findInArray(fa1, 5, 30);
    runner.test("findInArray 30 in {10,20,30,40,50} found", found1 != nullptr);
    if (found1) runner.assertEquals("findInArray 30 value correct", 30, *found1);
    runner.test("findInArray 30 points to arr[2]", found1 == &fa1[2]);

    const int* found2 = findInArray(fa1, 5, 10);
    runner.test("findInArray 10 (first element) found", found2 == &fa1[0]);

    const int* found3 = findInArray(fa1, 5, 50);
    runner.test("findInArray 50 (last element) found", found3 == &fa1[4]);

    const int* found4 = findInArray(fa1, 5, 99);
    runner.test("findInArray 99 not found (nullptr)", found4 == nullptr);

    const int* found5 = findInArray(fa1, 0, 10);
    runner.test("findInArray empty array (nullptr)", found5 == nullptr);

    int fa2[] = {5, 5, 5};
    const int* found6 = findInArray(fa2, 3, 5);
    runner.test("findInArray returns FIRST occurrence", found6 == &fa2[0]);

    std::cout << std::endl;

    // ============================================================
    // TODO 3: reverseArray Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 3: reverseArray ---" << RESET << std::endl;

    int ra1[] = {1, 2, 3, 4, 5};
    int ra1_expected[] = {5, 4, 3, 2, 1};
    reverseArray(ra1, 5);
    runner.assertArrayEquals("reverse {1,2,3,4,5}", ra1_expected, ra1, 5);

    int ra2[] = {1, 2};
    int ra2_expected[] = {2, 1};
    reverseArray(ra2, 2);
    runner.assertArrayEquals("reverse {1,2}", ra2_expected, ra2, 2);

    int ra3[] = {42};
    int ra3_expected[] = {42};
    reverseArray(ra3, 1);
    runner.assertArrayEquals("reverse {42} (single)", ra3_expected, ra3, 1);

    int ra4[] = {1, 2, 3, 4};
    int ra4_expected[] = {4, 3, 2, 1};
    reverseArray(ra4, 4);
    runner.assertArrayEquals("reverse {1,2,3,4} (even length)", ra4_expected, ra4, 4);

    // Test size 0 doesn't crash
    reverseArray(ra4, 0);
    runner.test("reverse size 0 doesn't crash", true);

    std::cout << std::endl;

    // ============================================================
    // TODO 4: copyArray Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 4: copyArray ---" << RESET << std::endl;

    int cs1[] = {1, 2, 3};
    int cd1[3] = {};
    copyArray(cs1, cd1, 3);
    runner.assertArrayEquals("copy {1,2,3}", cs1, cd1, 3);

    int cs2[] = {42};
    int cd2[1] = {};
    copyArray(cs2, cd2, 1);
    runner.assertArrayEquals("copy {42} (single)", cs2, cd2, 1);

    int cs3[] = {-1, 0, 1};
    int cd3[3] = {};
    copyArray(cs3, cd3, 3);
    runner.assertArrayEquals("copy {-1,0,1}", cs3, cd3, 3);

    // Copy size 0 shouldn't crash
    int cd4[1] = {99};
    copyArray(cs1, cd4, 0);
    runner.assertEquals("copy size 0 doesn't modify dest", 99, cd4[0]);

    std::cout << std::endl;

    // ============================================================
    // TODO 5: countOccurrences Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 5: countOccurrences ---" << RESET << std::endl;

    int co1[] = {1, 2, 3, 2, 1, 2};
    runner.assertEquals("count 2 in {1,2,3,2,1,2}", 3, countOccurrences(co1, 6, 2));
    runner.assertEquals("count 1 in {1,2,3,2,1,2}", 2, countOccurrences(co1, 6, 1));
    runner.assertEquals("count 5 in {1,2,3,2,1,2}", 0, countOccurrences(co1, 6, 5));

    int co2[] = {7, 7, 7};
    runner.assertEquals("count 7 in {7,7,7}", 3, countOccurrences(co2, 3, 7));

    runner.assertEquals("count in empty (size 0)", 0, countOccurrences(co1, 0, 1));

    int co3[] = {42};
    runner.assertEquals("count 42 in {42}", 1, countOccurrences(co3, 1, 42));
    runner.assertEquals("count 0 in {42}", 0, countOccurrences(co3, 1, 0));

    std::cout << std::endl;

    // ============================================================
    // TODO 6: findMinMax Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 6: findMinMax ---" << RESET << std::endl;

    int mm1[] = {3, 1, 4, 1, 5, 9};
    int min1, max1;
    findMinMax(mm1, 6, &min1, &max1);
    runner.assertEquals("findMinMax {3,1,4,1,5,9} min=1", 1, min1);
    runner.assertEquals("findMinMax {3,1,4,1,5,9} max=9", 9, max1);

    int mm2[] = {42};
    int min2, max2;
    findMinMax(mm2, 1, &min2, &max2);
    runner.assertEquals("findMinMax {42} min=42", 42, min2);
    runner.assertEquals("findMinMax {42} max=42", 42, max2);

    int mm3[] = {5, 4, 3, 2, 1};
    int min3, max3;
    findMinMax(mm3, 5, &min3, &max3);
    runner.assertEquals("findMinMax {5,4,3,2,1} min=1", 1, min3);
    runner.assertEquals("findMinMax {5,4,3,2,1} max=5", 5, max3);

    int mm4[] = {-10, -20, -5, -30};
    int min4, max4;
    findMinMax(mm4, 4, &min4, &max4);
    runner.assertEquals("findMinMax {-10,-20,-5,-30} min=-30", -30, min4);
    runner.assertEquals("findMinMax {-10,-20,-5,-30} max=-5", -5, max4);

    int mm5[] = {7, 7, 7};
    int min5, max5;
    findMinMax(mm5, 3, &min5, &max5);
    runner.assertEquals("findMinMax {7,7,7} min=7", 7, min5);
    runner.assertEquals("findMinMax {7,7,7} max=7", 7, max5);

    std::cout << std::endl;

    runner.summary();
    return 0;
}
