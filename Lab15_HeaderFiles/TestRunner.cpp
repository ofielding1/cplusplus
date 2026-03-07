#define TESTING
#include "Animal.h"
#include "Calculator.h"

#include <iostream>
#include <string>
#include <sstream>

// NOTE: Compile with ALL .cpp files:
// g++ -Wall -Wextra -std=c++17 -o TestRunner.exe TestRunner.cpp Animal.cpp Calculator.cpp

int testsPassed = 0;
int testsFailed = 0;

void check(bool condition, const std::string& testName) {
    if (condition) {
        testsPassed++;
        std::cout << "  PASS: " << testName << std::endl;
    } else {
        testsFailed++;
        std::cout << "  FAIL: " << testName << std::endl;
    }
}

int main() {
    std::cout << "=== Lab 15: Header & Source Files - Test Runner ===" << std::endl;

    // ---- Animal Tests ----
    std::cout << "\n--- Animal Tests ---" << std::endl;

    Animal a1;
    check(a1.getName() == "Unknown", "Default constructor: name is Unknown");
    check(a1.getSound() == "...", "Default constructor: sound is ...");
    check(a1.getAge() == 0, "Default constructor: age is 0");

    Animal a2("Buddy", "Woof", 3);
    check(a2.getName() == "Buddy", "Param constructor: name is Buddy");
    check(a2.getSound() == "Woof", "Param constructor: sound is Woof");
    check(a2.getAge() == 3, "Param constructor: age is 3");

    Animal a3("Kitten", "Meow", -2);
    check(a3.getAge() == 0, "Negative age in constructor: set to 0");

    a2.setName("Max");
    check(a2.getName() == "Max", "setName to Max");

    a2.setSound("Bark");
    check(a2.getSound() == "Bark", "setSound to Bark");

    a2.setAge(5);
    check(a2.getAge() == 5, "setAge to 5");

    a2.setAge(-1);
    check(a2.getAge() == 5, "setAge(-1): age unchanged");

    check(a2.speak() == "Max says Bark!", "speak returns 'Max says Bark!'");

    Animal a4("Cat", "Meow", 2);
    check(a4.speak() == "Cat says Meow!", "speak returns 'Cat says Meow!'");

    // Test print output
    std::stringstream ss1;
    std::streambuf* old1 = std::cout.rdbuf(ss1.rdbuf());
    a4.print();
    std::cout.rdbuf(old1);
    std::string output1 = ss1.str();
    check(output1.find("Cat") != std::string::npos, "print() contains name");
    check(output1.find("Meow") != std::string::npos, "print() contains sound");
    check(output1.find("2") != std::string::npos, "print() contains age");

    // ---- Calculator Tests ----
    std::cout << "\n--- Calculator Tests ---" << std::endl;

    Calculator c1;
    check(c1.getResult() == 0.0, "Default constructor: result is 0");

    Calculator c2(10.0);
    check(c2.getResult() == 10.0, "Param constructor: result is 10");

    c1.add(5.0);
    check(c1.getResult() == 5.0, "0 + 5 = 5");

    c1.add(3.0);
    check(c1.getResult() == 8.0, "5 + 3 = 8");

    c1.subtract(2.0);
    check(c1.getResult() == 6.0, "8 - 2 = 6");

    c1.multiply(4.0);
    check(c1.getResult() == 24.0, "6 * 4 = 24");

    c1.divide(3.0);
    check(c1.getResult() == 8.0, "24 / 3 = 8");

    c1.divide(0.0);
    check(c1.getResult() == 8.0, "divide by 0: result unchanged");

    c1.clear();
    check(c1.getResult() == 0.0, "clear: result is 0");

    // Chain of operations
    Calculator c3(100.0);
    c3.subtract(50.0);
    c3.divide(2.0);
    c3.multiply(3.0);
    c3.add(10.0);
    check(c3.getResult() == 85.0, "100 - 50 / 2 * 3 + 10 = 85");

    // Negative numbers
    Calculator c4;
    c4.subtract(5.0);
    check(c4.getResult() == -5.0, "0 - 5 = -5");

    c4.multiply(-2.0);
    check(c4.getResult() == 10.0, "-5 * -2 = 10");

    // ---- Summary ----
    std::cout << "\n========================================" << std::endl;
    std::cout << "Results: " << testsPassed << " passed, " << testsFailed << " failed";
    std::cout << " out of " << (testsPassed + testsFailed) << " tests" << std::endl;
    if (testsFailed == 0) {
        std::cout << "ALL TESTS PASSED!" << std::endl;
    }
    std::cout << "========================================" << std::endl;

    return testsFailed > 0 ? 1 : 0;
}
