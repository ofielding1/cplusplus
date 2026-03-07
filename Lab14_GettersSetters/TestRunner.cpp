#define TESTING
#include "Lab.cpp"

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
    std::cout << "=== Lab 14: Getters, Setters & Encapsulation - Test Runner ===" << std::endl;

    // ---- Person Tests ----
    std::cout << "\n--- Person Tests ---" << std::endl;

    Person p1("John", "Smith", 20);
    check(p1.getFirstName() == "John", "getFirstName returns John");
    check(p1.getLastName() == "Smith", "getLastName returns Smith");
    check(p1.getAge() == 20, "getAge returns 20");

    p1.setFirstName("Jane");
    check(p1.getFirstName() == "Jane", "setFirstName to Jane");

    p1.setLastName("Doe");
    check(p1.getLastName() == "Doe", "setLastName to Doe");

    p1.setAge(30);
    check(p1.getAge() == 30, "setAge to 30");

    p1.setAge(-5);
    check(p1.getAge() == 30, "setAge(-5): age unchanged");

    p1.setAge(200);
    check(p1.getAge() == 30, "setAge(200): age unchanged");

    p1.setAge(0);
    check(p1.getAge() == 0, "setAge(0): valid, age is 0");

    p1.setAge(150);
    check(p1.getAge() == 150, "setAge(150): valid, age is 150");

    Person p2("Bob", "Builder", -10);
    check(p2.getAge() == 0, "Constructor with negative age: set to 0");

    Person p3("Eve", "Extra", 999);
    check(p3.getAge() == 0, "Constructor with age 999: set to 0");

    // Test print output
    Person p4("John", "Smith", 20);
    std::stringstream ss1;
    std::streambuf* old1 = std::cout.rdbuf(ss1.rdbuf());
    p4.print();
    std::cout.rdbuf(old1);
    std::string output1 = ss1.str();
    check(output1.find("John") != std::string::npos, "print() contains first name");
    check(output1.find("Smith") != std::string::npos, "print() contains last name");
    check(output1.find("20") != std::string::npos, "print() contains age");

    // ---- Product Tests ----
    std::cout << "\n--- Product Tests ---" << std::endl;

    Product prod1("P001", "Widget", 9.99, 5);
    check(prod1.getProductID() == "P001", "getProductID returns P001");
    check(prod1.getName() == "Widget", "getName returns Widget");
    check(prod1.getPrice() == 9.99, "getPrice returns 9.99");
    check(prod1.getQuantity() == 5, "getQuantity returns 5");

    double total = prod1.getTotalValue();
    check(total > 49.9 && total < 50.0, "getTotalValue is ~49.95");

    prod1.setPrice(19.99);
    check(prod1.getPrice() == 19.99, "setPrice to 19.99");

    prod1.setPrice(-5.0);
    check(prod1.getPrice() == 19.99, "setPrice(-5): price unchanged");

    prod1.setQuantity(10);
    check(prod1.getQuantity() == 10, "setQuantity to 10");

    prod1.setQuantity(-3);
    check(prod1.getQuantity() == 10, "setQuantity(-3): qty unchanged");

    Product prod2("P002", "Gadget", -10.0, -5);
    check(prod2.getPrice() == 0.0, "Constructor negative price: set to 0");
    check(prod2.getQuantity() == 0, "Constructor negative qty: set to 0");

    // Test print output
    std::stringstream ss2;
    std::streambuf* old2 = std::cout.rdbuf(ss2.rdbuf());
    prod1.print();
    std::cout.rdbuf(old2);
    std::string output2 = ss2.str();
    check(output2.find("P001") != std::string::npos, "print() contains product ID");
    check(output2.find("Widget") != std::string::npos, "print() contains name");

    // ---- GradeBook Tests ----
    std::cout << "\n--- GradeBook Tests ---" << std::endl;

    GradeBook gb1("Alice", 90, 85, 92);
    check(gb1.getStudentName() == "Alice", "getStudentName returns Alice");
    check(gb1.getScore(0) == 90, "getScore(0) returns 90");
    check(gb1.getScore(1) == 85, "getScore(1) returns 85");
    check(gb1.getScore(2) == 92, "getScore(2) returns 92");
    check(gb1.getScore(-1) == -1, "getScore(-1) out of bounds: returns -1");
    check(gb1.getScore(3) == -1, "getScore(3) out of bounds: returns -1");

    double avg = gb1.getAverage();
    check(avg > 88.9 && avg < 89.1, "getAverage is ~89.0");

    gb1.setStudentName("Bob");
    check(gb1.getStudentName() == "Bob", "setStudentName to Bob");

    gb1.setScore(0, 100);
    check(gb1.getScore(0) == 100, "setScore(0, 100): score updated");

    gb1.setScore(1, -10);
    check(gb1.getScore(1) == 0, "setScore(1, -10): clamped to 0");

    gb1.setScore(2, 150);
    check(gb1.getScore(2) == 100, "setScore(2, 150): clamped to 100");

    gb1.setScore(5, 50);
    check(gb1.getScore(0) == 100, "setScore(5, 50): out of bounds, no change");

    GradeBook gb2("Charlie", -10, 200, 50);
    check(gb2.getScore(0) == 0, "Constructor: score -10 clamped to 0");
    check(gb2.getScore(1) == 100, "Constructor: score 200 clamped to 100");
    check(gb2.getScore(2) == 50, "Constructor: score 50 unchanged");

    // Test print output
    GradeBook gb3("Dana", 80, 90, 70);
    std::stringstream ss3;
    std::streambuf* old3 = std::cout.rdbuf(ss3.rdbuf());
    gb3.print();
    std::cout.rdbuf(old3);
    std::string output3 = ss3.str();
    check(output3.find("Dana") != std::string::npos, "print() contains student name");
    check(output3.find("80") != std::string::npos, "print() contains score 80");
    check(output3.find("90") != std::string::npos, "print() contains score 90");
    check(output3.find("70") != std::string::npos, "print() contains score 70");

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
