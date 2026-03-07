// Lab 17: Object Arrays & the Roster Pattern - Test Runner
// Compile: g++ -Wall -Wextra -std=c++17 -o TestRunner.exe TestRunner.cpp

#define TESTING
#include "Lab.cpp"

#include <iostream>
#include <sstream>
#include <string>
#include <cassert>

int totalTests = 0;
int passedTests = 0;

void test(const std::string& name, bool condition) {
    totalTests++;
    if (condition) {
        passedTests++;
        std::cout << "  PASS: " << name << std::endl;
    } else {
        std::cout << "  FAIL: " << name << std::endl;
    }
}

// Helper: capture stdout during a callable
template<typename Func>
std::string captureOutput(Func f) {
    std::streambuf* oldBuf = std::cout.rdbuf();
    std::ostringstream oss;
    std::cout.rdbuf(oss.rdbuf());
    f();
    std::cout.rdbuf(oldBuf);
    return oss.str();
}

int main() {
    std::cout << "=== Lab 17: Object Arrays & the Roster Pattern ===" << std::endl;
    std::cout << std::endl;

    // ========================================
    // Section 1: Constructor
    // ========================================
    std::cout << "--- Constructor Tests ---" << std::endl;
    {
        Roster r;
        test("Constructor: slot 0 is nullptr", r.getStudentAt(0) == nullptr);
        test("Constructor: slot 1 is nullptr", r.getStudentAt(1) == nullptr);
        test("Constructor: slot 2 is nullptr", r.getStudentAt(2) == nullptr);
        test("Constructor: slot 3 is nullptr", r.getStudentAt(3) == nullptr);
        test("Constructor: slot 4 is nullptr", r.getStudentAt(4) == nullptr);
    }
    std::cout << std::endl;

    // ========================================
    // Section 2: getStudentAt (bounds checking)
    // ========================================
    std::cout << "--- getStudentAt Tests ---" << std::endl;
    {
        Roster r;
        test("getStudentAt(-1) returns nullptr", r.getStudentAt(-1) == nullptr);
        test("getStudentAt(5) returns nullptr", r.getStudentAt(5) == nullptr);
        test("getStudentAt(100) returns nullptr", r.getStudentAt(100) == nullptr);
    }
    std::cout << std::endl;

    // ========================================
    // Section 3: add()
    // ========================================
    std::cout << "--- add() Tests ---" << std::endl;
    {
        Roster r;
        r.add("A1", "John", "Smith", "john@email.com", 20, 30, 35, 40, DegreeProgram::SECURITY);

        test("add: slot 0 is not nullptr after add", r.getStudentAt(0) != nullptr);
        test("add: slot 1 is still nullptr", r.getStudentAt(1) == nullptr);
        test("add: student ID is correct", r.getStudentAt(0)->getStudentID() == "A1");
        test("add: first name is correct", r.getStudentAt(0)->getFirstName() == "John");
        test("add: last name is correct", r.getStudentAt(0)->getLastName() == "Smith");
        test("add: email is correct", r.getStudentAt(0)->getEmail() == "john@email.com");
        test("add: age is correct", r.getStudentAt(0)->getAge() == 20);
        test("add: daysInCourse[0] is correct", r.getStudentAt(0)->getDaysInCourse(0) == 30);
        test("add: daysInCourse[1] is correct", r.getStudentAt(0)->getDaysInCourse(1) == 35);
        test("add: daysInCourse[2] is correct", r.getStudentAt(0)->getDaysInCourse(2) == 40);
        test("add: degree program is correct",
             r.getStudentAt(0)->getDegreeProgram() == DegreeProgram::SECURITY);
    }
    std::cout << std::endl;

    std::cout << "--- add() Multiple Students ---" << std::endl;
    {
        Roster r;
        r.add("A1", "John", "Smith", "john@email.com", 20, 30, 35, 40, DegreeProgram::SECURITY);
        r.add("A2", "Suzan", "Erickson", "suzan@email.com", 19, 50, 30, 40, DegreeProgram::NETWORK);
        r.add("A3", "Jack", "Napoli", "jack@email.com", 22, 20, 40, 33, DegreeProgram::SOFTWARE);

        test("add multiple: slot 0 has A1", r.getStudentAt(0)->getStudentID() == "A1");
        test("add multiple: slot 1 has A2", r.getStudentAt(1)->getStudentID() == "A2");
        test("add multiple: slot 2 has A3", r.getStudentAt(2)->getStudentID() == "A3");
        test("add multiple: slot 3 still nullptr", r.getStudentAt(3) == nullptr);
    }
    std::cout << std::endl;

    std::cout << "--- add() Fill All 5 Slots ---" << std::endl;
    {
        Roster r;
        r.add("S1", "A", "A", "a@a.com", 20, 10, 20, 30, DegreeProgram::SECURITY);
        r.add("S2", "B", "B", "b@b.com", 21, 11, 21, 31, DegreeProgram::NETWORK);
        r.add("S3", "C", "C", "c@c.com", 22, 12, 22, 32, DegreeProgram::SOFTWARE);
        r.add("S4", "D", "D", "d@d.com", 23, 13, 23, 33, DegreeProgram::SECURITY);
        r.add("S5", "E", "E", "e@e.com", 24, 14, 24, 34, DegreeProgram::NETWORK);

        test("add 5: slot 0 has S1", r.getStudentAt(0)->getStudentID() == "S1");
        test("add 5: slot 4 has S5", r.getStudentAt(4)->getStudentID() == "S5");
    }
    std::cout << std::endl;

    // ========================================
    // Section 4: printAll()
    // ========================================
    std::cout << "--- printAll() Tests ---" << std::endl;
    {
        Roster r;
        r.add("A1", "John", "Smith", "john@email.com", 20, 30, 35, 40, DegreeProgram::SECURITY);
        r.add("A2", "Suzan", "Erickson", "suzan@email.com", 19, 50, 30, 40, DegreeProgram::NETWORK);

        std::string output = captureOutput([&]() { r.printAll(); });

        test("printAll: output contains A1", output.find("A1") != std::string::npos);
        test("printAll: output contains John", output.find("John") != std::string::npos);
        test("printAll: output contains A2", output.find("A2") != std::string::npos);
        test("printAll: output contains Suzan", output.find("Suzan") != std::string::npos);
    }
    {
        Roster r;
        std::string output = captureOutput([&]() { r.printAll(); });
        test("printAll: empty roster prints nothing", output.empty());
    }
    std::cout << std::endl;

    // ========================================
    // Section 5: remove()
    // ========================================
    std::cout << "--- remove() Tests ---" << std::endl;
    {
        Roster r;
        r.add("A1", "John", "Smith", "john@email.com", 20, 30, 35, 40, DegreeProgram::SECURITY);
        r.add("A2", "Suzan", "Erickson", "suzan@email.com", 19, 50, 30, 40, DegreeProgram::NETWORK);
        r.add("A3", "Jack", "Napoli", "jack@email.com", 22, 20, 40, 33, DegreeProgram::SOFTWARE);

        r.remove("A2");
        test("remove: A2 slot is nullptr after remove", r.getStudentAt(1) == nullptr);
        test("remove: A1 still exists", r.getStudentAt(0) != nullptr);
        test("remove: A3 still exists", r.getStudentAt(2) != nullptr);
    }
    {
        Roster r;
        r.add("A1", "John", "Smith", "john@email.com", 20, 30, 35, 40, DegreeProgram::SECURITY);

        std::string output = captureOutput([&]() { r.remove("NOTEXIST"); });
        test("remove non-existent: prints error message",
             output.find("Student with ID NOTEXIST not found") != std::string::npos);
        test("remove non-existent: original student untouched", r.getStudentAt(0) != nullptr);
    }
    {
        Roster r;
        r.add("A1", "John", "Smith", "john@email.com", 20, 30, 35, 40, DegreeProgram::SECURITY);
        r.remove("A1");

        std::string output = captureOutput([&]() { r.remove("A1"); });
        test("remove already-removed: prints error message",
             output.find("Student with ID A1 not found") != std::string::npos);
    }
    {
        // printAll should skip removed students
        Roster r;
        r.add("A1", "John", "Smith", "john@email.com", 20, 30, 35, 40, DegreeProgram::SECURITY);
        r.add("A2", "Suzan", "Erickson", "suzan@email.com", 19, 50, 30, 40, DegreeProgram::NETWORK);
        r.remove("A1");
        std::string output = captureOutput([&]() { r.printAll(); });
        test("remove + printAll: removed student not printed",
             output.find("John") == std::string::npos);
        test("remove + printAll: remaining student still printed",
             output.find("Suzan") != std::string::npos);
    }
    std::cout << std::endl;

    // ========================================
    // Section 6: printAverageDaysInCourse()
    // ========================================
    std::cout << "--- printAverageDaysInCourse() Tests ---" << std::endl;
    {
        Roster r;
        // days: 30, 35, 40 => average = 35
        r.add("A1", "John", "Smith", "john@email.com", 20, 30, 35, 40, DegreeProgram::SECURITY);

        std::string output = captureOutput([&]() { r.printAverageDaysInCourse("A1"); });
        test("avgDays: output contains student ID",
             output.find("A1") != std::string::npos);
        test("avgDays: output contains correct average (35)",
             output.find("35") != std::string::npos);
    }
    {
        Roster r;
        // days: 10, 20, 30 => average = 20
        r.add("B1", "Test", "User", "test@email.com", 25, 10, 20, 30, DegreeProgram::SOFTWARE);

        std::string output = captureOutput([&]() { r.printAverageDaysInCourse("B1"); });
        test("avgDays: (10+20+30)/3 = 20",
             output.find("20") != std::string::npos);
    }
    {
        Roster r;
        r.add("A1", "John", "Smith", "john@email.com", 20, 30, 35, 40, DegreeProgram::SECURITY);

        std::string output = captureOutput([&]() { r.printAverageDaysInCourse("NOPE"); });
        test("avgDays: not found prints error",
             output.find("Student with ID NOPE not found") != std::string::npos);
    }
    std::cout << std::endl;

    // ========================================
    // Section 7: printInvalidEmails()
    // ========================================
    std::cout << "--- printInvalidEmails() Tests ---" << std::endl;
    {
        Roster r;
        r.add("A1", "John", "Smith", "john@email.com", 20, 10, 20, 30, DegreeProgram::SECURITY);
        // Missing '@'
        r.add("A2", "Bad", "AtSign", "bademailcom", 21, 10, 20, 30, DegreeProgram::NETWORK);
        // Missing '.'
        r.add("A3", "Bad", "Dot", "bad@emailcom", 22, 10, 20, 30, DegreeProgram::SOFTWARE);
        // Has space
        r.add("A4", "Bad", "Space", "bad @email.com", 23, 10, 20, 30, DegreeProgram::SECURITY);

        std::string output = captureOutput([&]() { r.printInvalidEmails(); });

        test("invalidEmails: valid email NOT printed",
             output.find("john@email.com") == std::string::npos);
        test("invalidEmails: missing '@' is printed",
             output.find("bademailcom") != std::string::npos);
        test("invalidEmails: missing '.' is printed",
             output.find("bad@emailcom") != std::string::npos);
        test("invalidEmails: space in email is printed",
             output.find("bad @email.com") != std::string::npos);
    }
    {
        Roster r;
        r.add("A1", "Good", "Email", "valid@test.com", 20, 10, 20, 30, DegreeProgram::SECURITY);

        std::string output = captureOutput([&]() { r.printInvalidEmails(); });
        test("invalidEmails: all valid prints nothing", output.empty());
    }
    std::cout << std::endl;

    // ========================================
    // Section 8: printByDegreeProgram()
    // ========================================
    std::cout << "--- printByDegreeProgram() Tests ---" << std::endl;
    {
        Roster r;
        r.add("A1", "John", "Smith", "john@email.com", 20, 30, 35, 40, DegreeProgram::SECURITY);
        r.add("A2", "Suzan", "Erickson", "suzan@email.com", 19, 50, 30, 40, DegreeProgram::NETWORK);
        r.add("A3", "Jack", "Napoli", "jack@email.com", 22, 20, 40, 33, DegreeProgram::SOFTWARE);
        r.add("A4", "Amy", "Lee", "amy@email.com", 21, 15, 25, 35, DegreeProgram::SOFTWARE);

        std::string secOutput = captureOutput([&]() {
            r.printByDegreeProgram(DegreeProgram::SECURITY);
        });
        test("byDegree SECURITY: contains John",
             secOutput.find("John") != std::string::npos);
        test("byDegree SECURITY: does not contain Suzan",
             secOutput.find("Suzan") == std::string::npos);
        test("byDegree SECURITY: does not contain Jack",
             secOutput.find("Jack") == std::string::npos);

        std::string swOutput = captureOutput([&]() {
            r.printByDegreeProgram(DegreeProgram::SOFTWARE);
        });
        test("byDegree SOFTWARE: contains Jack",
             swOutput.find("Jack") != std::string::npos);
        test("byDegree SOFTWARE: contains Amy",
             swOutput.find("Amy") != std::string::npos);
        test("byDegree SOFTWARE: does not contain John",
             swOutput.find("John") == std::string::npos);
    }
    std::cout << std::endl;

    // ========================================
    // Section 9: Destructor (no crash)
    // ========================================
    std::cout << "--- Destructor Tests ---" << std::endl;
    {
        Roster* r = new Roster();
        r->add("A1", "John", "Smith", "john@email.com", 20, 30, 35, 40, DegreeProgram::SECURITY);
        r->add("A2", "Suzan", "Erickson", "suzan@email.com", 19, 50, 30, 40, DegreeProgram::NETWORK);
        r->add("A3", "Jack", "Napoli", "jack@email.com", 22, 20, 40, 33, DegreeProgram::SOFTWARE);
        delete r;  // Should not crash or leak
        test("Destructor: delete roster with students does not crash", true);
    }
    {
        Roster* r = new Roster();
        delete r;  // Empty roster delete
        test("Destructor: delete empty roster does not crash", true);
    }
    {
        Roster* r = new Roster();
        r->add("A1", "John", "Smith", "john@email.com", 20, 30, 35, 40, DegreeProgram::SECURITY);
        r->remove("A1");
        delete r;  // Roster where all students already removed
        test("Destructor: delete roster after all removed does not crash", true);
    }
    std::cout << std::endl;

    // ========================================
    // Results
    // ========================================
    std::cout << "=============================" << std::endl;
    std::cout << "Tests passed: " << passedTests << " / " << totalTests << std::endl;
    if (passedTests == totalTests) {
        std::cout << "ALL TESTS PASSED! You're ready for the WGU capstone!" << std::endl;
    } else {
        std::cout << "Some tests failed. Keep going!" << std::endl;
    }
    std::cout << "=============================" << std::endl;

    return 0;
}
