#include <iostream>
#include <string>
#include <vector>
#include <memory>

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
    std::cout << CYAN << "  Lab 12: Smart Pointers - Tests" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ============================================================
    // TODO 1: makeUnique Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 1: makeUnique ---" << RESET << std::endl;

    auto mu1 = makeUnique(42);
    runner.test("makeUnique(42) not nullptr", mu1 != nullptr);
    if (mu1) runner.assertEquals("makeUnique(42) value", 42, *mu1);

    auto mu2 = makeUnique(0);
    runner.test("makeUnique(0) not nullptr", mu2 != nullptr);
    if (mu2) runner.assertEquals("makeUnique(0) value", 0, *mu2);

    auto mu3 = makeUnique(-99);
    if (mu3) runner.assertEquals("makeUnique(-99) value", -99, *mu3);

    auto mu4 = makeUnique(1000000);
    if (mu4) runner.assertEquals("makeUnique(1000000) value", 1000000, *mu4);

    std::cout << std::endl;

    // ============================================================
    // TODO 2: makeUniqueArray Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 2: makeUniqueArray ---" << RESET << std::endl;

    auto mua1 = makeUniqueArray(3, 7);
    runner.test("makeUniqueArray(3,7) not nullptr", mua1 != nullptr);
    if (mua1) {
        runner.assertEquals("makeUniqueArray(3,7) [0]", 7, mua1[0]);
        runner.assertEquals("makeUniqueArray(3,7) [1]", 7, mua1[1]);
        runner.assertEquals("makeUniqueArray(3,7) [2]", 7, mua1[2]);
    }

    auto mua2 = makeUniqueArray(1, 42);
    runner.test("makeUniqueArray(1,42) not nullptr", mua2 != nullptr);
    if (mua2) {
        runner.assertEquals("makeUniqueArray(1,42) [0]", 42, mua2[0]);
    }

    auto mua3 = makeUniqueArray(0, 5);
    runner.test("makeUniqueArray(0,5) is nullptr", mua3 == nullptr);

    auto mua4 = makeUniqueArray(-1, 5);
    runner.test("makeUniqueArray(-1,5) is nullptr", mua4 == nullptr);

    auto mua5 = makeUniqueArray(4, 0);
    runner.test("makeUniqueArray(4,0) not nullptr", mua5 != nullptr);
    if (mua5) {
        runner.assertEquals("makeUniqueArray(4,0) fill with 0", 0, mua5[0]);
        runner.assertEquals("makeUniqueArray(4,0) last element", 0, mua5[3]);
    }

    auto mua6 = makeUniqueArray(3, -10);
    runner.test("makeUniqueArray(3,-10) not nullptr", mua6 != nullptr);
    if (mua6) {
        runner.assertEquals("makeUniqueArray(3,-10) negative fill", -10, mua6[0]);
    }

    std::cout << std::endl;

    // ============================================================
    // TODO 3: transferOwnership Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 3: transferOwnership ---" << RESET << std::endl;

    // Normal transfer
    auto to1 = std::make_unique<int>(42);
    auto to1_result = transferOwnership(to1);
    runner.test("transfer: result not nullptr", to1_result != nullptr);
    if (to1_result) runner.assertEquals("transfer: value preserved", 42, *to1_result);
    runner.test("transfer: source is nullptr", to1 == nullptr);

    // Transfer with different value
    auto to2 = std::make_unique<int>(-5);
    auto to2_result = transferOwnership(to2);
    if (to2_result) runner.assertEquals("transfer: negative value preserved", -5, *to2_result);
    runner.test("transfer: source null after", to2 == nullptr);

    // Transfer from nullptr source
    std::unique_ptr<int> to3;
    auto to3_result = transferOwnership(to3);
    runner.test("transfer: nullptr source gives nullptr", to3_result == nullptr);

    std::cout << std::endl;

    // ============================================================
    // TODO 4: makeShared Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 4: makeShared ---" << RESET << std::endl;

    auto ms1 = makeShared(42);
    runner.test("makeShared(42) not nullptr", ms1 != nullptr);
    if (ms1) {
        runner.assertEquals("makeShared(42) value", 42, *ms1);
        runner.assertEquals("makeShared(42) use_count", 1L, ms1.use_count());

        // Test shared ownership
        {
            auto ms2 = ms1;  // Copy - count goes up
            runner.assertEquals("shared copy: use_count is 2", 2L, ms1.use_count());
            runner.assertEquals("shared copy: same value", 42, *ms2);
        }
        // ms2 destroyed - count goes back down
        runner.assertEquals("after copy destroyed: use_count is 1", 1L, ms1.use_count());
    }

    auto ms3 = makeShared(0);
    if (ms3) runner.assertEquals("makeShared(0) value", 0, *ms3);

    auto ms4 = makeShared(-100);
    if (ms4) runner.assertEquals("makeShared(-100) value", -100, *ms4);

    std::cout << std::endl;

    // ============================================================
    // TODO 5: countOwners Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 5: countOwners ---" << RESET << std::endl;

    // 1 owner -> function gets copy -> returns 2
    auto co1 = std::make_shared<int>(10);
    runner.assertEquals("countOwners (1 external owner)", 2, countOwners(co1));
    // Verify original count is back to 1 after function returns
    runner.assertEquals("original count restored to 1", 1L, co1.use_count());

    // 2 owners -> function gets copy -> returns 3
    auto co2 = co1;  // now 2 owners
    runner.assertEquals("countOwners (2 external owners)", 3, countOwners(co1));

    // 3 owners -> function gets copy -> returns 4
    auto co3 = co1;  // now 3 owners
    runner.assertEquals("countOwners (3 external owners)", 4, countOwners(co1));

    std::cout << std::endl;

    // ============================================================
    // TODO 6: convertToSmart Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 6: convertToSmart ---" << RESET << std::endl;

    // Normal conversion
    int* raw1 = new int[3]{10, 20, 30};
    auto cts1 = convertToSmart(raw1, 3);
    runner.test("convertToSmart not nullptr", cts1 != nullptr);
    if (cts1) {
        runner.assertEquals("convertToSmart [0]", 10, cts1[0]);
        runner.assertEquals("convertToSmart [1]", 20, cts1[1]);
        runner.assertEquals("convertToSmart [2]", 30, cts1[2]);
    }

    // Single element
    int* raw2 = new int[1]{99};
    auto cts2 = convertToSmart(raw2, 1);
    runner.test("convertToSmart single not nullptr", cts2 != nullptr);
    if (cts2) {
        runner.assertEquals("convertToSmart single value", 99, cts2[0]);
    }

    // nullptr input
    auto cts3 = convertToSmart(nullptr, 5);
    runner.test("convertToSmart nullptr returns empty", cts3 == nullptr);

    // size 0
    auto cts4 = convertToSmart(nullptr, 0);
    runner.test("convertToSmart size 0 returns empty", cts4 == nullptr);

    // Negative size
    auto cts5 = convertToSmart(nullptr, -1);
    runner.test("convertToSmart negative size returns empty", cts5 == nullptr);

    std::cout << std::endl;

    runner.summary();
    return 0;
}
