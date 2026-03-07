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
            std::cout << std::endl << GREEN << "All tests passed! Project 2 complete!" << RESET << std::endl;
        }
        std::cout << CYAN << "========================================" << RESET << std::endl;
    }
};

int main() {
    TestRunner runner;

    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << CYAN << "  Project 2: Memory Manager - Tests" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ============================================================
    // PART 1: init & destroy
    // ============================================================
    std::cout << YELLOW << "--- PART 1: init & destroy ---" << RESET << std::endl;

    // Default init
    DynamicArray a1;
    init(a1);
    runner.test("init default: data not nullptr", a1.data != nullptr);
    runner.assertEquals("init default: size is 0", 0, a1.size);
    runner.assertEquals("init default: capacity is 4", 4, a1.capacity);
    destroy(a1);

    // Custom capacity
    DynamicArray a2;
    init(a2, 10);
    runner.test("init(10): data not nullptr", a2.data != nullptr);
    runner.assertEquals("init(10): capacity is 10", 10, a2.capacity);
    runner.assertEquals("init(10): size is 0", 0, a2.size);
    destroy(a2);

    // Invalid capacity defaults to 4
    DynamicArray a3;
    init(a3, 0);
    runner.assertEquals("init(0): capacity defaults to 4", 4, a3.capacity);
    destroy(a3);

    DynamicArray a4;
    init(a4, -5);
    runner.assertEquals("init(-5): capacity defaults to 4", 4, a4.capacity);
    destroy(a4);

    // Destroy sets everything to 0/nullptr
    DynamicArray a5;
    init(a5);
    pushBack(a5, 10);
    destroy(a5);
    runner.test("destroy: data is nullptr", a5.data == nullptr);
    runner.assertEquals("destroy: size is 0", 0, a5.size);
    runner.assertEquals("destroy: capacity is 0", 0, a5.capacity);

    // Double destroy doesn't crash
    destroy(a5);
    runner.test("double destroy: no crash", a5.data == nullptr);

    std::cout << std::endl;

    // ============================================================
    // PART 2: pushBack
    // ============================================================
    std::cout << YELLOW << "--- PART 2: pushBack ---" << RESET << std::endl;

    DynamicArray b1;
    init(b1, 2);

    pushBack(b1, 10);
    runner.assertEquals("pushBack first: size is 1", 1, b1.size);
    runner.assertEquals("pushBack first: data[0] is 10", 10, b1.data[0]);

    pushBack(b1, 20);
    runner.assertEquals("pushBack second: size is 2", 2, b1.size);
    runner.assertEquals("pushBack second: data[1] is 20", 20, b1.data[1]);

    // This should trigger a grow (capacity 2 -> 4)
    pushBack(b1, 30);
    runner.assertEquals("pushBack grow: size is 3", 3, b1.size);
    runner.test("pushBack grow: capacity >= 4", b1.capacity >= 4);
    runner.assertEquals("pushBack grow: data[0] preserved", 10, b1.data[0]);
    runner.assertEquals("pushBack grow: data[1] preserved", 20, b1.data[1]);
    runner.assertEquals("pushBack grow: data[2] is 30", 30, b1.data[2]);

    // Push more to trigger another grow
    pushBack(b1, 40);
    pushBack(b1, 50);
    runner.assertEquals("pushBack many: size is 5", 5, b1.size);
    runner.test("pushBack many: capacity >= 8", b1.capacity >= 8);
    runner.assertEquals("pushBack many: data[4] is 50", 50, b1.data[4]);

    // Push negative values
    pushBack(b1, -99);
    runner.assertEquals("pushBack negative: value stored", -99, b1.data[5]);

    destroy(b1);

    std::cout << std::endl;

    // ============================================================
    // PART 3: popBack
    // ============================================================
    std::cout << YELLOW << "--- PART 3: popBack ---" << RESET << std::endl;

    DynamicArray c1;
    init(c1);
    pushBack(c1, 10);
    pushBack(c1, 20);
    pushBack(c1, 30);

    runner.assertEquals("popBack: returns 30", 30, popBack(c1));
    runner.assertEquals("popBack: size is 2", 2, c1.size);

    runner.assertEquals("popBack: returns 20", 20, popBack(c1));
    runner.assertEquals("popBack: size is 1", 1, c1.size);

    runner.assertEquals("popBack: returns 10", 10, popBack(c1));
    runner.assertEquals("popBack: size is 0", 0, c1.size);

    // Pop from empty
    runner.assertEquals("popBack empty: returns -1", -1, popBack(c1));
    runner.assertEquals("popBack empty: size still 0", 0, c1.size);

    destroy(c1);

    std::cout << std::endl;

    // ============================================================
    // PART 4: get
    // ============================================================
    std::cout << YELLOW << "--- PART 4: get ---" << RESET << std::endl;

    DynamicArray d1;
    init(d1);
    pushBack(d1, 100);
    pushBack(d1, 200);
    pushBack(d1, 300);

    runner.assertEquals("get(0)", 100, get(d1, 0));
    runner.assertEquals("get(1)", 200, get(d1, 1));
    runner.assertEquals("get(2)", 300, get(d1, 2));

    // Out of bounds
    runner.assertEquals("get(3) out of bounds", -1, get(d1, 3));
    runner.assertEquals("get(-1) out of bounds", -1, get(d1, -1));
    runner.assertEquals("get(100) out of bounds", -1, get(d1, 100));

    // Empty array
    DynamicArray d2;
    init(d2);
    runner.assertEquals("get(0) empty array", -1, get(d2, 0));

    destroy(d1);
    destroy(d2);

    std::cout << std::endl;

    // ============================================================
    // PART 5: set
    // ============================================================
    std::cout << YELLOW << "--- PART 5: set ---" << RESET << std::endl;

    DynamicArray e1;
    init(e1);
    pushBack(e1, 10);
    pushBack(e1, 20);
    pushBack(e1, 30);

    runner.test("set(0, 99) returns true", set(e1, 0, 99));
    runner.assertEquals("set(0, 99) value updated", 99, e1.data[0]);

    runner.test("set(2, -5) returns true", set(e1, 2, -5));
    runner.assertEquals("set(2, -5) value updated", -5, e1.data[2]);

    // Out of bounds
    runner.test("set(3, 1) returns false", !set(e1, 3, 1));
    runner.test("set(-1, 1) returns false", !set(e1, -1, 1));

    // Verify other elements unchanged
    runner.assertEquals("set: data[1] unchanged", 20, e1.data[1]);

    destroy(e1);

    std::cout << std::endl;

    // ============================================================
    // PART 6: find
    // ============================================================
    std::cout << YELLOW << "--- PART 6: find ---" << RESET << std::endl;

    DynamicArray f1;
    init(f1);
    pushBack(f1, 10);
    pushBack(f1, 20);
    pushBack(f1, 30);
    pushBack(f1, 20);

    runner.assertEquals("find(10) at beginning", 0, find(f1, 10));
    runner.assertEquals("find(20) first occurrence", 1, find(f1, 20));
    runner.assertEquals("find(30) at index 2", 2, find(f1, 30));
    runner.assertEquals("find(99) not found", -1, find(f1, 99));

    // Empty array
    DynamicArray f2;
    init(f2);
    runner.assertEquals("find in empty array", -1, find(f2, 10));

    destroy(f1);
    destroy(f2);

    std::cout << std::endl;

    // ============================================================
    // PART 7: toString
    // ============================================================
    std::cout << YELLOW << "--- PART 7: toString ---" << RESET << std::endl;

    DynamicArray g1;
    init(g1);
    runner.assertEquals("toString empty", std::string("[]"), toString(g1));

    pushBack(g1, 10);
    runner.assertEquals("toString single", std::string("[10]"), toString(g1));

    pushBack(g1, 20);
    pushBack(g1, 30);
    runner.assertEquals("toString multiple", std::string("[10, 20, 30]"), toString(g1));

    // Negative values
    DynamicArray g2;
    init(g2);
    pushBack(g2, -1);
    pushBack(g2, 0);
    pushBack(g2, 1);
    runner.assertEquals("toString negatives", std::string("[-1, 0, 1]"), toString(g2));

    destroy(g1);
    destroy(g2);

    std::cout << std::endl;

    // ============================================================
    // PART 8: insertAt
    // ============================================================
    std::cout << YELLOW << "--- PART 8: insertAt ---" << RESET << std::endl;

    DynamicArray h1;
    init(h1);
    pushBack(h1, 10);
    pushBack(h1, 30);

    // Insert in middle
    insertAt(h1, 1, 20);
    runner.assertEquals("insertAt middle: size", 3, h1.size);
    runner.assertEquals("insertAt middle: toString", std::string("[10, 20, 30]"), toString(h1));

    // Insert at beginning
    insertAt(h1, 0, 5);
    runner.assertEquals("insertAt beginning: toString", std::string("[5, 10, 20, 30]"), toString(h1));

    // Insert at end (same as pushBack)
    insertAt(h1, 4, 40);
    runner.assertEquals("insertAt end: toString", std::string("[5, 10, 20, 30, 40]"), toString(h1));

    // Insert out of bounds (should do nothing)
    int sizeBeforeInvalid = h1.size;
    insertAt(h1, -1, 99);
    runner.assertEquals("insertAt(-1): size unchanged", sizeBeforeInvalid, h1.size);

    insertAt(h1, 100, 99);
    runner.assertEquals("insertAt(100): size unchanged", sizeBeforeInvalid, h1.size);

    // Insert triggers grow
    DynamicArray h2;
    init(h2, 2);
    pushBack(h2, 1);
    pushBack(h2, 2);
    insertAt(h2, 1, 99);  // Full, should grow
    runner.assertEquals("insertAt grow: size", 3, h2.size);
    runner.assertEquals("insertAt grow: toString", std::string("[1, 99, 2]"), toString(h2));

    destroy(h1);
    destroy(h2);

    std::cout << std::endl;

    // ============================================================
    // PART 9: removeAt
    // ============================================================
    std::cout << YELLOW << "--- PART 9: removeAt ---" << RESET << std::endl;

    DynamicArray i1;
    init(i1);
    pushBack(i1, 10);
    pushBack(i1, 20);
    pushBack(i1, 30);
    pushBack(i1, 40);

    // Remove from middle
    removeAt(i1, 1);
    runner.assertEquals("removeAt middle: size", 3, i1.size);
    runner.assertEquals("removeAt middle: toString", std::string("[10, 30, 40]"), toString(i1));

    // Remove from beginning
    removeAt(i1, 0);
    runner.assertEquals("removeAt beginning: toString", std::string("[30, 40]"), toString(i1));

    // Remove from end
    removeAt(i1, 1);
    runner.assertEquals("removeAt end: toString", std::string("[30]"), toString(i1));

    // Remove last element
    removeAt(i1, 0);
    runner.assertEquals("removeAt last: toString", std::string("[]"), toString(i1));
    runner.assertEquals("removeAt last: size", 0, i1.size);

    // Remove out of bounds
    removeAt(i1, 0);
    runner.assertEquals("removeAt empty: size unchanged", 0, i1.size);

    DynamicArray i2;
    init(i2);
    pushBack(i2, 10);
    removeAt(i2, 5);
    runner.assertEquals("removeAt out of bounds: size unchanged", 1, i2.size);
    removeAt(i2, -1);
    runner.assertEquals("removeAt negative: size unchanged", 1, i2.size);

    destroy(i1);
    destroy(i2);

    std::cout << std::endl;

    // ============================================================
    // PART 10: Integration Tests
    // ============================================================
    std::cout << YELLOW << "--- PART 10: Integration ---" << RESET << std::endl;

    DynamicArray z;
    init(z, 2);

    // Build up
    for (int i = 1; i <= 10; i++) {
        pushBack(z, i * 10);
    }
    runner.assertEquals("integration: 10 pushBacks", 10, z.size);
    runner.assertEquals("integration: toString",
        std::string("[10, 20, 30, 40, 50, 60, 70, 80, 90, 100]"), toString(z));

    // Find and modify
    int idx = find(z, 50);
    runner.assertEquals("integration: find 50", 4, idx);
    set(z, idx, 55);
    runner.assertEquals("integration: after set", 55, get(z, 4));

    // Insert and remove
    insertAt(z, 0, 5);
    runner.assertEquals("integration: insert at 0", std::string("[5, 10, 20, 30, 40, 55, 60, 70, 80, 90, 100]"), toString(z));

    removeAt(z, 0);
    runner.assertEquals("integration: remove at 0", std::string("[10, 20, 30, 40, 55, 60, 70, 80, 90, 100]"), toString(z));

    // Pop all
    int count = z.size;
    for (int i = 0; i < count; i++) {
        popBack(z);
    }
    runner.assertEquals("integration: pop all", std::string("[]"), toString(z));
    runner.assertEquals("integration: size is 0", 0, z.size);

    destroy(z);

    std::cout << std::endl;

    runner.summary();
    return 0;
}
