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

    void assertVectorEquals(const std::string& name, const std::vector<int>& expected, const std::vector<int>& actual) {
        if (expected == actual) {
            std::cout << GREEN << "[PASS]" << RESET << " " << name << std::endl;
            passed++;
        } else {
            std::cout << RED << "[FAIL]" << RESET << " " << name << std::endl;
            std::cout << "       Expected: {";
            for (size_t i = 0; i < expected.size(); i++) {
                std::cout << expected[i] << (i < expected.size()-1 ? ", " : "");
            }
            std::cout << "}" << std::endl;
            std::cout << "       Got:      {";
            for (size_t i = 0; i < actual.size(); i++) {
                std::cout << actual[i] << (i < actual.size()-1 ? ", " : "");
            }
            std::cout << "}" << std::endl;
            failed++;
            failures.push_back(name);
        }
    }

    void assertStringVectorEquals(const std::string& name, const std::vector<std::string>& expected, const std::vector<std::string>& actual) {
        if (expected == actual) {
            std::cout << GREEN << "[PASS]" << RESET << " " << name << std::endl;
            passed++;
        } else {
            std::cout << RED << "[FAIL]" << RESET << " " << name << std::endl;
            std::cout << "       Expected: {";
            for (size_t i = 0; i < expected.size(); i++) {
                std::cout << "\"" << expected[i] << "\"" << (i < expected.size()-1 ? ", " : "");
            }
            std::cout << "}" << std::endl;
            std::cout << "       Got:      {";
            for (size_t i = 0; i < actual.size(); i++) {
                std::cout << "\"" << actual[i] << "\"" << (i < actual.size()-1 ? ", " : "");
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
    std::cout << CYAN << "  Lab 4a: Edge Cases - Tests" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ============================================================
    // TODO 1: histogram Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 1: histogram ---" << RESET << std::endl;

    std::vector<int> h1 = histogram("hello");
    runner.assertEquals("histogram(\"hello\") e=1", 1, h1[4]);
    runner.assertEquals("histogram(\"hello\") h=1", 1, h1[7]);
    runner.assertEquals("histogram(\"hello\") l=2", 2, h1[11]);
    runner.assertEquals("histogram(\"hello\") o=1", 1, h1[14]);
    runner.assertEquals("histogram(\"hello\") a=0", 0, h1[0]);

    std::vector<int> h2 = histogram("Hello");
    runner.assertEquals("histogram(\"Hello\") H ignored, e=1", 1, h2[4]);
    runner.assertEquals("histogram(\"Hello\") h=0 (H is uppercase)", 0, h2[7]);

    std::vector<int> h3 = histogram("");
    runner.assertEquals("histogram(\"\") returns 26 zeros", 26, (int)h3.size());
    runner.assertEquals("histogram(\"\") all zeros", 0, h3[0] + h3[12] + h3[25]);

    std::vector<int> h4 = histogram("123!@#");
    runner.assertEquals("histogram(\"123!@#\") all zeros", 0, h4[0] + h4[12] + h4[25]);

    std::vector<int> h5 = histogram("aaa");
    runner.assertEquals("histogram(\"aaa\") a=3", 3, h5[0]);

    std::cout << std::endl;

    // ============================================================
    // TODO 2: normalizeSpaces Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 2: normalizeSpaces ---" << RESET << std::endl;

    runner.assertEquals("normalizeSpaces basic", std::string("Hello World"), normalizeSpaces("  Hello   World  "));
    runner.assertEquals("normalizeSpaces already normal", std::string("Hello"), normalizeSpaces("Hello"));
    runner.assertEquals("normalizeSpaces only spaces", std::string(""), normalizeSpaces("   "));
    runner.assertEquals("normalizeSpaces empty", std::string(""), normalizeSpaces(""));
    runner.assertEquals("normalizeSpaces multiple words", std::string("a b c"), normalizeSpaces("  a  b  c  "));
    runner.assertEquals("normalizeSpaces single char", std::string("x"), normalizeSpaces("x"));
    runner.assertEquals("normalizeSpaces single char with spaces", std::string("x"), normalizeSpaces("  x  "));
    runner.assertEquals("normalizeSpaces no extra spaces", std::string("hello world"), normalizeSpaces("hello world"));

    std::cout << std::endl;

    // ============================================================
    // TODO 3: splitString Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 3: splitString ---" << RESET << std::endl;

    runner.assertStringVectorEquals("split \"a,b,c\" by ','", {"a", "b", "c"}, splitString("a,b,c", ','));
    runner.assertStringVectorEquals("split \"hello\" by ',' (no delim)", {"hello"}, splitString("hello", ','));
    runner.assertStringVectorEquals("split \"\" by ',' (empty)", {}, splitString("", ','));
    runner.assertStringVectorEquals("split \"a,,b\" by ',' (consecutive)", {"a", "", "b"}, splitString("a,,b", ','));
    runner.assertStringVectorEquals("split \",a,\" by ',' (start/end)", {"", "a", ""}, splitString(",a,", ','));
    runner.assertStringVectorEquals("split \"a\" by ','", {"a"}, splitString("a", ','));
    runner.assertStringVectorEquals("split \",\" by ','", {"", ""}, splitString(",", ','));
    runner.assertStringVectorEquals("split \",,\" by ','", {"", "", ""}, splitString(",,", ','));

    std::cout << std::endl;

    // ============================================================
    // TODO 4: joinStrings Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 4: joinStrings ---" << RESET << std::endl;

    runner.assertEquals("join {a,b,c} with -", std::string("a-b-c"), joinStrings({"a", "b", "c"}, "-"));
    runner.assertEquals("join {hello} with -", std::string("hello"), joinStrings({"hello"}, "-"));
    runner.assertEquals("join {} with -", std::string(""), joinStrings({}, "-"));
    runner.assertEquals("join {a,b} with ', '", std::string("a, b"), joinStrings({"a", "b"}, ", "));
    runner.assertEquals("join {,,} with -", std::string("--"), joinStrings({"", "", ""}, "-"));
    runner.assertEquals("join {a} with long delim", std::string("a"), joinStrings({"a"}, "---"));
    runner.assertEquals("join {a,b,c} with empty", std::string("abc"), joinStrings({"a", "b", "c"}, ""));

    std::cout << std::endl;

    // ============================================================
    // TODO 5: rotateLeft Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 5: rotateLeft ---" << RESET << std::endl;

    std::vector<int> r1 = {1, 2, 3, 4, 5};
    rotateLeft(r1, 2);
    runner.assertVectorEquals("rotate {1,2,3,4,5} left by 2", {3, 4, 5, 1, 2}, r1);

    std::vector<int> r2 = {1, 2, 3};
    rotateLeft(r2, 1);
    runner.assertVectorEquals("rotate {1,2,3} left by 1", {2, 3, 1}, r2);

    std::vector<int> r3 = {1, 2, 3};
    rotateLeft(r3, 0);
    runner.assertVectorEquals("rotate {1,2,3} left by 0", {1, 2, 3}, r3);

    std::vector<int> r4 = {1, 2, 3};
    rotateLeft(r4, 3);
    runner.assertVectorEquals("rotate {1,2,3} left by 3 (full)", {1, 2, 3}, r4);

    std::vector<int> r5 = {1, 2, 3};
    rotateLeft(r5, 4);
    runner.assertVectorEquals("rotate {1,2,3} left by 4 (k > size)", {2, 3, 1}, r5);

    std::vector<int> r6 = {};
    rotateLeft(r6, 5);
    runner.assertVectorEquals("rotate {} left by 5 (empty)", {}, r6);

    std::vector<int> r7 = {1};
    rotateLeft(r7, 100);
    runner.assertVectorEquals("rotate {1} left by 100 (single)", {1}, r7);

    std::cout << std::endl;

    // ============================================================
    // TODO 6: removeDuplicates Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 6: removeDuplicates ---" << RESET << std::endl;

    std::vector<int> d1 = {1, 1, 2, 2, 2, 3};
    removeDuplicates(d1);
    runner.assertVectorEquals("removeDuplicates {1,1,2,2,2,3}", {1, 2, 3}, d1);

    std::vector<int> d2 = {1, 2, 1, 2};
    removeDuplicates(d2);
    runner.assertVectorEquals("removeDuplicates {1,2,1,2} (not consecutive)", {1, 2, 1, 2}, d2);

    std::vector<int> d3 = {1, 1, 1, 1};
    removeDuplicates(d3);
    runner.assertVectorEquals("removeDuplicates {1,1,1,1}", {1}, d3);

    std::vector<int> d4 = {1, 2, 3};
    removeDuplicates(d4);
    runner.assertVectorEquals("removeDuplicates {1,2,3} (no dupes)", {1, 2, 3}, d4);

    std::vector<int> d5 = {1};
    removeDuplicates(d5);
    runner.assertVectorEquals("removeDuplicates {1} (single)", {1}, d5);

    std::vector<int> d6 = {};
    removeDuplicates(d6);
    runner.assertVectorEquals("removeDuplicates {} (empty)", {}, d6);

    std::vector<int> d7 = {1, 1, 2, 3, 3};
    removeDuplicates(d7);
    runner.assertVectorEquals("removeDuplicates {1,1,2,3,3}", {1, 2, 3}, d7);

    std::cout << std::endl;

    runner.summary();
    return 0;
}
