#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <climits>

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

    void assertDoubleEquals(const std::string& name, double expected, double actual, double epsilon = 0.001) {
        if (std::abs(expected - actual) < epsilon) {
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

    void assertDoubleVectorEquals(const std::string& name, const std::vector<double>& expected, const std::vector<double>& actual, double epsilon = 0.001) {
        bool match = (expected.size() == actual.size());
        if (match) {
            for (size_t i = 0; i < expected.size(); i++) {
                if (std::abs(expected[i] - actual[i]) >= epsilon) {
                    match = false;
                    break;
                }
            }
        }
        if (match) {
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
    std::cout << CYAN << "  Lab 3a: State Tracking - Tests" << RESET << std::endl;
    std::cout << CYAN << "========================================" << RESET << std::endl;
    std::cout << std::endl;

    // ============================================================
    // TODO 1: findMinMax Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 1: findMinMax ---" << RESET << std::endl;

    int min, max;

    findMinMax({3, 1, 4, 1, 5}, min, max);
    runner.assertEquals("{3,1,4,1,5} min = 1", 1, min);
    runner.assertEquals("{3,1,4,1,5} max = 5", 5, max);

    findMinMax({5}, min, max);
    runner.assertEquals("{5} min = 5 (single)", 5, min);
    runner.assertEquals("{5} max = 5 (single)", 5, max);

    findMinMax({-3, -1, -4}, min, max);
    runner.assertEquals("{-3,-1,-4} min = -4", -4, min);
    runner.assertEquals("{-3,-1,-4} max = -1", -1, max);

    findMinMax({1, 2, 3, 4, 5}, min, max);
    runner.assertEquals("{1,2,3,4,5} min = 1", 1, min);
    runner.assertEquals("{1,2,3,4,5} max = 5", 5, max);

    findMinMax({5, 4, 3, 2, 1}, min, max);
    runner.assertEquals("{5,4,3,2,1} min = 1", 1, min);
    runner.assertEquals("{5,4,3,2,1} max = 5", 5, max);

    findMinMax({}, min, max);
    runner.assertEquals("{} (empty) min = 0", 0, min);
    runner.assertEquals("{} (empty) max = 0", 0, max);

    std::cout << std::endl;

    // ============================================================
    // TODO 2: secondLargest Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 2: secondLargest ---" << RESET << std::endl;

    runner.assertEquals("secondLargest({3,1,4,1,5}) = 4", 4, secondLargest({3, 1, 4, 1, 5}));
    runner.assertEquals("secondLargest({1,2,3,4,5}) = 4", 4, secondLargest({1, 2, 3, 4, 5}));
    runner.assertEquals("secondLargest({5,4,3,2,1}) = 4", 4, secondLargest({5, 4, 3, 2, 1}));
    runner.assertEquals("secondLargest({1,2}) = 1", 1, secondLargest({1, 2}));
    runner.assertEquals("secondLargest({2,1}) = 1", 1, secondLargest({2, 1}));
    runner.assertEquals("secondLargest({5,5,5}) = INT_MIN (one unique)", INT_MIN, secondLargest({5, 5, 5}));
    runner.assertEquals("secondLargest({1}) = INT_MIN (single)", INT_MIN, secondLargest({1}));
    runner.assertEquals("secondLargest({}) = INT_MIN (empty)", INT_MIN, secondLargest({}));
    runner.assertEquals("secondLargest({-1,-2,-3}) = -2", -2, secondLargest({-1, -2, -3}));
    runner.assertEquals("secondLargest({1,1,2,2}) = 1", 1, secondLargest({1, 1, 2, 2}));

    std::cout << std::endl;

    // ============================================================
    // TODO 3: countTransitions Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 3: countTransitions ---" << RESET << std::endl;

    int starts, ends;

    countTransitions("Hello World", starts, ends);
    runner.assertEquals("\"Hello World\" starts = 2", 2, starts);
    runner.assertEquals("\"Hello World\" ends = 2", 2, ends);

    countTransitions("  Hello  ", starts, ends);
    runner.assertEquals("\"  Hello  \" starts = 1", 1, starts);
    runner.assertEquals("\"  Hello  \" ends = 1", 1, ends);

    countTransitions("Hi", starts, ends);
    runner.assertEquals("\"Hi\" starts = 1", 1, starts);
    runner.assertEquals("\"Hi\" ends = 1", 1, ends);

    countTransitions("", starts, ends);
    runner.assertEquals("\"\" (empty) starts = 0", 0, starts);
    runner.assertEquals("\"\" (empty) ends = 0", 0, ends);

    countTransitions("   ", starts, ends);
    runner.assertEquals("\"   \" (spaces) starts = 0", 0, starts);
    runner.assertEquals("\"   \" (spaces) ends = 0", 0, ends);

    countTransitions("a b c", starts, ends);
    runner.assertEquals("\"a b c\" starts = 3", 3, starts);
    runner.assertEquals("\"a b c\" ends = 3", 3, ends);

    countTransitions("Hello", starts, ends);
    runner.assertEquals("\"Hello\" starts = 1", 1, starts);
    runner.assertEquals("\"Hello\" ends = 1", 1, ends);

    std::cout << std::endl;

    // ============================================================
    // TODO 4: runningAverage Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 4: runningAverage ---" << RESET << std::endl;

    runner.assertDoubleVectorEquals("runningAverage({1,2,3,4})", {1.0, 1.5, 2.0, 2.5}, runningAverage({1, 2, 3, 4}));
    runner.assertDoubleVectorEquals("runningAverage({10})", {10.0}, runningAverage({10}));
    runner.assertDoubleVectorEquals("runningAverage({})", {}, runningAverage({}));
    runner.assertDoubleVectorEquals("runningAverage({2,4,6})", {2.0, 3.0, 4.0}, runningAverage({2, 4, 6}));
    runner.assertDoubleVectorEquals("runningAverage({5,5,5,5})", {5.0, 5.0, 5.0, 5.0}, runningAverage({5, 5, 5, 5}));
    runner.assertDoubleVectorEquals("runningAverage({1,3})", {1.0, 2.0}, runningAverage({1, 3}));

    std::cout << std::endl;

    // ============================================================
    // TODO 5: findPeaks Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 5: findPeaks ---" << RESET << std::endl;

    runner.assertVectorEquals("findPeaks({1,3,2,4,1})", {3, 4}, findPeaks({1, 3, 2, 4, 1}));
    runner.assertVectorEquals("findPeaks({1,2,3,4,5}) (increasing)", {}, findPeaks({1, 2, 3, 4, 5}));
    runner.assertVectorEquals("findPeaks({5,4,3,2,1}) (decreasing)", {}, findPeaks({5, 4, 3, 2, 1}));
    runner.assertVectorEquals("findPeaks({1,3,1})", {3}, findPeaks({1, 3, 1}));
    runner.assertVectorEquals("findPeaks({1,2})", {}, findPeaks({1, 2}));
    runner.assertVectorEquals("findPeaks({})", {}, findPeaks({}));
    runner.assertVectorEquals("findPeaks({5})", {}, findPeaks({5}));
    runner.assertVectorEquals("findPeaks({1,5,2,5,1})", {5, 5}, findPeaks({1, 5, 2, 5, 1}));
    runner.assertVectorEquals("findPeaks({1,2,2,1}) (plateau)", {}, findPeaks({1, 2, 2, 1}));

    std::cout << std::endl;

    // ============================================================
    // TODO 6: longestStreak Tests
    // ============================================================
    std::cout << YELLOW << "--- TODO 6: longestStreak ---" << RESET << std::endl;

    runner.assertEquals("longestStreak({1,1,2,2,2,1}) = 3", 3, longestStreak({1, 1, 2, 2, 2, 1}));
    runner.assertEquals("longestStreak({1,2,3,4}) = 1 (all different)", 1, longestStreak({1, 2, 3, 4}));
    runner.assertEquals("longestStreak({5,5,5,5}) = 4 (all same)", 4, longestStreak({5, 5, 5, 5}));
    runner.assertEquals("longestStreak({1}) = 1", 1, longestStreak({1}));
    runner.assertEquals("longestStreak({}) = 0", 0, longestStreak({}));
    runner.assertEquals("longestStreak({1,1,1,2,2}) = 3 (streak at start)", 3, longestStreak({1, 1, 1, 2, 2}));
    runner.assertEquals("longestStreak({1,2,2,2,2}) = 4 (streak at end)", 4, longestStreak({1, 2, 2, 2, 2}));
    runner.assertEquals("longestStreak({1,1,2,2}) = 2 (tie)", 2, longestStreak({1, 1, 2, 2}));
    runner.assertEquals("longestStreak({1,2,1,2,1}) = 1", 1, longestStreak({1, 2, 1, 2, 1}));

    std::cout << std::endl;

    runner.summary();
    return 0;
}
