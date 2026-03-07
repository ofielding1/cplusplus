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
        bool match = true;
        for (int i = 0; i < size; i++) {
            if (expected[i] != actual[i]) {
                match = false;
                break;
            }
        }
        if (match) {
            std::cout << GREEN << "[PASS]" << RESET << " " << name << std::endl;
            passed++;
        } else {
            std::cout << RED << "[FAIL]" << RESET << " " << name << std::endl;
            std::cout << "       Expected: {";
            for (int i = 0; i < size; i++) std::cout << (i ? "," : "") << expected[i];
            std::cout << "}, Got: {";
            for (int i = 0; i < size; i++) std::cout << (i ? "," : "") << actual[i];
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
    std::cout << CYAN << "  Lab 11: Memory Debugging - Tests" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ============================================================
    // TODO 1: safeCopy Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 1: safeCopy ---" << RESET << std::endl;

    // Normal copy - dest is larger
    int sc1_src[] = {1, 2, 3};
    int sc1_dest[5] = {};
    bool sc1_result = safeCopy(sc1_src, 3, sc1_dest, 5);
    runner.test("safeCopy fits (3 into 5)", sc1_result == true);
    int sc1_exp[] = {1, 2, 3};
    runner.assertArrayEquals("safeCopy values correct", sc1_exp, sc1_dest, 3);

    // Truncated copy - dest is smaller
    int sc2_dest[2] = {};
    bool sc2_result = safeCopy(sc1_src, 3, sc2_dest, 2);
    runner.test("safeCopy truncated (3 into 2)", sc2_result == false);
    int sc2_exp[] = {1, 2};
    runner.assertArrayEquals("safeCopy truncated values", sc2_exp, sc2_dest, 2);

    // Exact fit
    int sc3_dest[3] = {};
    bool sc3_result = safeCopy(sc1_src, 3, sc3_dest, 3);
    runner.test("safeCopy exact fit (3 into 3)", sc3_result == true);

    // Empty source
    int sc4_dest[3] = {99, 99, 99};
    bool sc4_result = safeCopy(sc1_src, 0, sc4_dest, 3);
    runner.test("safeCopy empty source", sc4_result == true);

    // Null source
    int sc5_dest[3] = {};
    bool sc5_result = safeCopy(nullptr, 3, sc5_dest, 3);
    runner.test("safeCopy null source returns false", sc5_result == false);

    // Null dest
    bool sc6_result = safeCopy(sc1_src, 3, nullptr, 3);
    runner.test("safeCopy null dest returns false", sc6_result == false);

    // destSize 0 with elements to copy
    int sc7_dest[1] = {};
    bool sc7_result = safeCopy(sc1_src, 3, sc7_dest, 0);
    runner.test("safeCopy destSize 0 returns false", sc7_result == false);

    std::cout << std::endl;

    // ============================================================
    // TODO 2: safeNew Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 2: safeNew ---" << RESET << std::endl;

    // Normal allocation
    int* sn1 = safeNew(5);
    runner.test("safeNew(5) not nullptr", sn1 != nullptr);
    if (sn1) {
        bool allZero = true;
        for (int i = 0; i < 5; i++) {
            if (sn1[i] != 0) allZero = false;
        }
        runner.test("safeNew(5) all zeros", allZero);
        delete[] sn1;
    }

    // Single element
    int* sn2 = safeNew(1);
    runner.test("safeNew(1) not nullptr", sn2 != nullptr);
    if (sn2) {
        runner.assertEquals("safeNew(1) value is 0", 0, sn2[0]);
        delete[] sn2;
    }

    // Size 0
    int* sn3 = safeNew(0);
    runner.test("safeNew(0) returns nullptr", sn3 == nullptr);

    // Negative size
    int* sn4 = safeNew(-5);
    runner.test("safeNew(-5) returns nullptr", sn4 == nullptr);

    // Large allocation
    int* sn5 = safeNew(1000);
    runner.test("safeNew(1000) not nullptr", sn5 != nullptr);
    if (sn5) {
        runner.assertEquals("safeNew(1000) first element 0", 0, sn5[0]);
        runner.assertEquals("safeNew(1000) last element 0", 0, sn5[999]);
        delete[] sn5;
    }

    std::cout << std::endl;

    // ============================================================
    // TODO 3: safeDelete Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 3: safeDelete ---" << RESET << std::endl;

    // Normal delete
    int* sd1 = new int(42);
    safeDelete(sd1);
    runner.test("safeDelete sets ptr to nullptr", sd1 == nullptr);

    // Already nullptr
    int* sd2 = nullptr;
    safeDelete(sd2);
    runner.test("safeDelete on nullptr (no crash)", sd2 == nullptr);

    // Double safeDelete
    int* sd3 = new int(99);
    safeDelete(sd3);
    safeDelete(sd3);
    runner.test("safeDelete double call (no crash)", sd3 == nullptr);

    // Verify pattern works
    int* sd4 = new int(7);
    runner.test("safeDelete: ptr not null before", sd4 != nullptr);
    safeDelete(sd4);
    runner.test("safeDelete: ptr null after", sd4 == nullptr);

    std::cout << std::endl;

    // ============================================================
    // TODO 4: safeDeleteArray Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 4: safeDeleteArray ---" << RESET << std::endl;

    // Normal delete array
    int* sda1 = new int[5]{1, 2, 3, 4, 5};
    int sda1_size = 5;
    safeDeleteArray(sda1, sda1_size);
    runner.test("safeDeleteArray ptr is nullptr", sda1 == nullptr);
    runner.assertEquals("safeDeleteArray size is 0", 0, sda1_size);

    // Already nullptr
    int* sda2 = nullptr;
    int sda2_size = 0;
    safeDeleteArray(sda2, sda2_size);
    runner.test("safeDeleteArray on nullptr (no crash)", sda2 == nullptr);

    // Size was non-zero but ptr is null (edge case)
    int* sda3 = nullptr;
    int sda3_size = 10;
    safeDeleteArray(sda3, sda3_size);
    runner.test("safeDeleteArray null ptr resets size", sda3 == nullptr);
    runner.assertEquals("safeDeleteArray size reset to 0", 0, sda3_size);

    std::cout << std::endl;

    // ============================================================
    // TODO 5: safeResize Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 5: safeResize ---" << RESET << std::endl;

    // Grow: 3 -> 5
    int* sr1 = new int[3]{10, 20, 30};
    sr1 = safeResize(sr1, 3, 5);
    runner.test("safeResize grow not nullptr", sr1 != nullptr);
    if (sr1) {
        runner.assertEquals("safeResize grow [0]", 10, sr1[0]);
        runner.assertEquals("safeResize grow [1]", 20, sr1[1]);
        runner.assertEquals("safeResize grow [2]", 30, sr1[2]);
        runner.assertEquals("safeResize grow [3] (new, zero)", 0, sr1[3]);
        runner.assertEquals("safeResize grow [4] (new, zero)", 0, sr1[4]);
        delete[] sr1;
    }

    // Shrink: 5 -> 2
    int* sr2 = new int[5]{10, 20, 30, 40, 50};
    sr2 = safeResize(sr2, 5, 2);
    runner.test("safeResize shrink not nullptr", sr2 != nullptr);
    if (sr2) {
        runner.assertEquals("safeResize shrink [0]", 10, sr2[0]);
        runner.assertEquals("safeResize shrink [1]", 20, sr2[1]);
        delete[] sr2;
    }

    // Same size
    int* sr3 = new int[3]{7, 8, 9};
    sr3 = safeResize(sr3, 3, 3);
    runner.test("safeResize same size not nullptr", sr3 != nullptr);
    if (sr3) {
        runner.assertEquals("safeResize same [0]", 7, sr3[0]);
        runner.assertEquals("safeResize same [2]", 9, sr3[2]);
        delete[] sr3;
    }

    // newSize 0
    int* sr4 = new int[3]{1, 2, 3};
    sr4 = safeResize(sr4, 3, 0);
    runner.test("safeResize to 0 returns nullptr", sr4 == nullptr);

    // old is nullptr
    int* sr5 = safeResize(nullptr, 0, 3);
    runner.test("safeResize from nullptr not nullptr", sr5 != nullptr);
    if (sr5) {
        runner.assertEquals("safeResize from nullptr [0]", 0, sr5[0]);
        runner.assertEquals("safeResize from nullptr [2]", 0, sr5[2]);
        delete[] sr5;
    }

    // Negative newSize
    int* sr6 = new int[2]{5, 6};
    sr6 = safeResize(sr6, 2, -1);
    runner.test("safeResize negative returns nullptr", sr6 == nullptr);

    std::cout << std::endl;

    // ============================================================
    // TODO 6: diagnosePointer Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 6: diagnosePointer ---" << RESET << std::endl;

    int dp_arr[5] = {10, 20, 30, 40, 50};

    runner.assertEquals("diagnosePointer nullptr", std::string("null"),
                        diagnosePointer(nullptr, dp_arr, 5));

    runner.assertEquals("diagnosePointer first element", std::string("valid"),
                        diagnosePointer(&dp_arr[0], dp_arr, 5));

    runner.assertEquals("diagnosePointer last element", std::string("valid"),
                        diagnosePointer(&dp_arr[4], dp_arr, 5));

    runner.assertEquals("diagnosePointer middle element", std::string("valid"),
                        diagnosePointer(&dp_arr[2], dp_arr, 5));

    runner.assertEquals("diagnosePointer one past end", std::string("out of bounds"),
                        diagnosePointer(dp_arr + 5, dp_arr, 5));

    runner.assertEquals("diagnosePointer before start", std::string("out of bounds"),
                        diagnosePointer(dp_arr - 1, dp_arr, 5));

    runner.assertEquals("diagnosePointer arraySize 0", std::string("out of bounds"),
                        diagnosePointer(dp_arr, dp_arr, 0));

    std::cout << std::endl;

    runner.summary();
    return 0;
}
