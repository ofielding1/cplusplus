#define TESTING
#include "Lab.cpp"

#include <sstream>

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
    std::cout << "=== Lab 13: Class Basics - Test Runner ===" << std::endl;

    // ---- Rectangle Tests ----
    std::cout << "\n--- Rectangle Tests ---" << std::endl;

    Rectangle r1;
    check(r1.getArea() == 1.0, "Default constructor: area is 1");
    check(r1.getPerimeter() == 4.0, "Default constructor: perimeter is 4");
    check(r1.isSquare() == true, "Default constructor: is square");

    Rectangle r2(5.0, 3.0);
    check(r2.getArea() == 15.0, "5x3: area is 15");
    check(r2.getPerimeter() == 16.0, "5x3: perimeter is 16");
    check(r2.isSquare() == false, "5x3: is not square");

    Rectangle r3(4.0, 4.0);
    check(r3.isSquare() == true, "4x4: is square");
    check(r3.getArea() == 16.0, "4x4: area is 16");
    check(r3.getPerimeter() == 16.0, "4x4: perimeter is 16");

    Rectangle r4(10.0, 0.5);
    check(r4.getArea() == 5.0, "10x0.5: area is 5");
    check(r4.getPerimeter() == 21.0, "10x0.5: perimeter is 21");

    // ---- Counter Tests ----
    std::cout << "\n--- Counter Tests ---" << std::endl;

    Counter c1;
    check(c1.getCount() == 0, "Default constructor: count is 0");

    c1.increment();
    check(c1.getCount() == 1, "After increment: count is 1");

    c1.increment();
    c1.increment();
    check(c1.getCount() == 3, "After 2 more increments: count is 3");

    c1.decrement();
    check(c1.getCount() == 2, "After decrement: count is 2");

    c1.reset();
    check(c1.getCount() == 0, "After reset: count is 0");

    c1.decrement();
    check(c1.getCount() == 0, "Decrement at 0: stays at 0");

    Counter c2(10);
    check(c2.getCount() == 10, "Parameterized constructor: count is 10");

    c2.decrement();
    c2.decrement();
    c2.decrement();
    check(c2.getCount() == 7, "After 3 decrements from 10: count is 7");

    c2.reset();
    check(c2.getCount() == 0, "Reset from 7: count is 0");

    Counter c3(0);
    c3.decrement();
    check(c3.getCount() == 0, "Constructed at 0, decrement: stays 0");

    // ---- BankAccount Tests ----
    std::cout << "\n--- BankAccount Tests ---" << std::endl;

    BankAccount acct1("Alice", 100.0);
    check(acct1.getOwnerName() == "Alice", "Owner name is Alice");
    check(acct1.getBalance() == 100.0, "Initial balance is 100");

    acct1.deposit(50.0);
    check(acct1.getBalance() == 150.0, "After deposit 50: balance is 150");

    acct1.deposit(-10.0);
    check(acct1.getBalance() == 150.0, "Deposit negative: balance unchanged");

    acct1.deposit(0.0);
    check(acct1.getBalance() == 150.0, "Deposit 0: balance unchanged");

    bool ok1 = acct1.withdraw(30.0);
    check(ok1 == true, "Withdraw 30: returns true");
    check(acct1.getBalance() == 120.0, "After withdraw 30: balance is 120");

    bool ok2 = acct1.withdraw(200.0);
    check(ok2 == false, "Withdraw 200 (> balance): returns false");
    check(acct1.getBalance() == 120.0, "After failed withdraw: balance unchanged");

    bool ok3 = acct1.withdraw(-5.0);
    check(ok3 == false, "Withdraw negative: returns false");

    bool ok4 = acct1.withdraw(0.0);
    check(ok4 == false, "Withdraw 0: returns false");

    BankAccount acct2("Bob", -50.0);
    check(acct2.getBalance() == 0.0, "Negative initial balance: set to 0");
    check(acct2.getOwnerName() == "Bob", "Owner name is Bob");

    BankAccount acct3("Charlie", 0.0);
    check(acct3.getBalance() == 0.0, "Zero initial balance: is 0");

    acct3.deposit(25.0);
    bool ok5 = acct3.withdraw(25.0);
    check(ok5 == true, "Withdraw exact balance: returns true");
    check(acct3.getBalance() == 0.0, "After withdrawing exact balance: is 0");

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
