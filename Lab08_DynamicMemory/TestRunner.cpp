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
    std::cout << CYAN << "  Lab 8: Dynamic Memory - Tests" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ============================================================
    // TODO 1: createInt Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 1: createInt ---" << RESET << std::endl;

    int* ci1 = createInt(42);
    runner.test("createInt(42) not nullptr", ci1 != nullptr);
    runner.assertEquals("createInt(42) value", 42, *ci1);
    delete ci1;

    int* ci2 = createInt(0);
    runner.assertEquals("createInt(0) value", 0, *ci2);
    delete ci2;

    int* ci3 = createInt(-100);
    runner.assertEquals("createInt(-100) value", -100, *ci3);
    delete ci3;

    std::cout << std::endl;

    // ============================================================
    // TODO 2: createArray Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 2: createArray ---" << RESET << std::endl;

    int* ca1 = createArray(3, 7);
    runner.test("createArray(3,7) not nullptr", ca1 != nullptr);
    int ca1_exp[] = {7, 7, 7};
    runner.assertArrayEquals("createArray(3,7) all sevens", ca1_exp, ca1, 3);
    delete[] ca1;

    int* ca2 = createArray(5, 0);
    int ca2_exp[] = {0, 0, 0, 0, 0};
    runner.assertArrayEquals("createArray(5,0) all zeros", ca2_exp, ca2, 5);
    delete[] ca2;

    int* ca3 = createArray(1, 42);
    runner.assertEquals("createArray(1,42) single element", 42, ca3[0]);
    delete[] ca3;

    int* ca4 = createArray(4, -1);
    int ca4_exp[] = {-1, -1, -1, -1};
    runner.assertArrayEquals("createArray(4,-1) negative fill", ca4_exp, ca4, 4);
    delete[] ca4;

    std::cout << std::endl;

    // ============================================================
    // TODO 3: duplicateArray Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 3: duplicateArray ---" << RESET << std::endl;

    int orig1[] = {1, 2, 3};
    int* dup1 = duplicateArray(orig1, 3);
    runner.assertArrayEquals("duplicateArray {1,2,3}", orig1, dup1, 3);
    runner.test("duplicateArray is separate memory", dup1 != orig1);
    delete[] dup1;

    int orig2[] = {42};
    int* dup2 = duplicateArray(orig2, 1);
    runner.assertEquals("duplicateArray {42} single", 42, dup2[0]);
    delete[] dup2;

    int orig3[] = {-5, 0, 5};
    int* dup3 = duplicateArray(orig3, 3);
    runner.assertArrayEquals("duplicateArray {-5,0,5}", orig3, dup3, 3);
    // Verify independence: modify copy, check original unchanged
    dup3[0] = 999;
    runner.assertEquals("duplicate is independent copy", -5, orig3[0]);
    delete[] dup3;

    std::cout << std::endl;

    // ============================================================
    // TODO 4: createRange Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 4: createRange ---" << RESET << std::endl;

    int* cr1 = createRange(1, 5);
    int cr1_exp[] = {1, 2, 3, 4, 5};
    runner.assertArrayEquals("createRange(1,5)", cr1_exp, cr1, 5);
    delete[] cr1;

    int* cr2 = createRange(10, 3);
    int cr2_exp[] = {10, 11, 12};
    runner.assertArrayEquals("createRange(10,3)", cr2_exp, cr2, 3);
    delete[] cr2;

    int* cr3 = createRange(-2, 4);
    int cr3_exp[] = {-2, -1, 0, 1};
    runner.assertArrayEquals("createRange(-2,4)", cr3_exp, cr3, 4);
    delete[] cr3;

    int* cr4 = createRange(0, 1);
    runner.assertEquals("createRange(0,1) single", 0, cr4[0]);
    delete[] cr4;

    std::cout << std::endl;

    // ============================================================
    // TODO 5: resizeArray Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 5: resizeArray ---" << RESET << std::endl;

    // Grow: 3 -> 5
    int rs1_old[] = {1, 2, 3};
    int* rs1 = resizeArray(rs1_old, 3, 5);
    int rs1_exp[] = {1, 2, 3, 0, 0};
    runner.assertArrayEquals("resize {1,2,3} to size 5", rs1_exp, rs1, 5);
    delete[] rs1;

    // Shrink: 5 -> 2
    int rs2_old[] = {10, 20, 30, 40, 50};
    int* rs2 = resizeArray(rs2_old, 5, 2);
    int rs2_exp[] = {10, 20};
    runner.assertArrayEquals("resize {10,20,30,40,50} to size 2", rs2_exp, rs2, 2);
    delete[] rs2;

    // Same size: 3 -> 3
    int rs3_old[] = {7, 8, 9};
    int* rs3 = resizeArray(rs3_old, 3, 3);
    int rs3_exp[] = {7, 8, 9};
    runner.assertArrayEquals("resize {7,8,9} to same size 3", rs3_exp, rs3, 3);
    delete[] rs3;

    // Grow from 1
    int rs4_old[] = {42};
    int* rs4 = resizeArray(rs4_old, 1, 4);
    int rs4_exp[] = {42, 0, 0, 0};
    runner.assertArrayEquals("resize {42} to size 4", rs4_exp, rs4, 4);
    delete[] rs4;

    // Shrink to 1
    int rs5_old[] = {1, 2, 3, 4, 5};
    int* rs5 = resizeArray(rs5_old, 5, 1);
    runner.assertEquals("resize {1,2,3,4,5} to size 1", 1, rs5[0]);
    delete[] rs5;

    std::cout << std::endl;

    // ============================================================
    // TODO 6: mergeArrays Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 6: mergeArrays ---" << RESET << std::endl;

    int ma[] = {1, 2, 3};
    int mb[] = {4, 5};
    int* m1 = mergeArrays(ma, 3, mb, 2);
    int m1_exp[] = {1, 2, 3, 4, 5};
    runner.assertArrayEquals("merge {1,2,3} + {4,5}", m1_exp, m1, 5);
    delete[] m1;

    int mc[] = {10};
    int md[] = {20};
    int* m2 = mergeArrays(mc, 1, md, 1);
    int m2_exp[] = {10, 20};
    runner.assertArrayEquals("merge {10} + {20}", m2_exp, m2, 2);
    delete[] m2;

    // Only first array
    int* m3 = mergeArrays(ma, 3, mb, 0);
    int m3_exp[] = {1, 2, 3};
    runner.assertArrayEquals("merge {1,2,3} + {} (b empty)", m3_exp, m3, 3);
    delete[] m3;

    // Only second array
    int* m4 = mergeArrays(ma, 0, mb, 2);
    int m4_exp[] = {4, 5};
    runner.assertArrayEquals("merge {} + {4,5} (a empty)", m4_exp, m4, 2);
    delete[] m4;

    int me[] = {-1, -2};
    int mf[] = {1, 2};
    int* m5 = mergeArrays(me, 2, mf, 2);
    int m5_exp[] = {-1, -2, 1, 2};
    runner.assertArrayEquals("merge {-1,-2} + {1,2}", m5_exp, m5, 4);
    delete[] m5;

    std::cout << std::endl;

    runner.summary();
    return 0;
}
