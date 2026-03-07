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
    std::cout << "=== Lab 16: Enums & String Parsing - Test Runner ===" << std::endl;

    // ---- DegreeProgram Enum Tests ----
    std::cout << "\n--- DegreeProgram Enum Tests ---" << std::endl;

    check(degreeProgramToString(DegreeProgram::SECURITY) == "SECURITY", "toString SECURITY");
    check(degreeProgramToString(DegreeProgram::NETWORK) == "NETWORK", "toString NETWORK");
    check(degreeProgramToString(DegreeProgram::SOFTWARE) == "SOFTWARE", "toString SOFTWARE");

    check(stringToDegreeProgram("SECURITY") == DegreeProgram::SECURITY, "fromString SECURITY");
    check(stringToDegreeProgram("NETWORK") == DegreeProgram::NETWORK, "fromString NETWORK");
    check(stringToDegreeProgram("SOFTWARE") == DegreeProgram::SOFTWARE, "fromString SOFTWARE");
    check(stringToDegreeProgram("UNKNOWN") == DegreeProgram::SOFTWARE, "fromString unknown defaults to SOFTWARE");

    // ---- countChar Tests ----
    std::cout << "\n--- countChar Tests ---" << std::endl;

    check(countChar("hello", 'l') == 2, "countChar 'l' in 'hello' = 2");
    check(countChar("hello", 'h') == 1, "countChar 'h' in 'hello' = 1");
    check(countChar("hello", 'z') == 0, "countChar 'z' in 'hello' = 0");
    check(countChar("", 'a') == 0, "countChar in empty string = 0");
    check(countChar("aaa", 'a') == 3, "countChar 'a' in 'aaa' = 3");
    check(countChar("a,b,c,d", ',') == 3, "countChar commas = 3");

    // ---- trim Tests ----
    std::cout << "\n--- trim Tests ---" << std::endl;

    check(trim("  hello  ") == "hello", "trim '  hello  '");
    check(trim("hello") == "hello", "trim 'hello' (no spaces)");
    check(trim("   ") == "", "trim all spaces");
    check(trim("") == "", "trim empty string");
    check(trim("  hi") == "hi", "trim leading spaces");
    check(trim("hi  ") == "hi", "trim trailing spaces");
    check(trim("hello world") == "hello world", "trim preserves inner spaces");

    // ---- getField Tests ----
    std::cout << "\n--- getField Tests ---" << std::endl;

    std::string csv = "A1,John,Smith,john@email.com,20";
    check(getField(csv, 0) == "A1", "getField index 0 = A1");
    check(getField(csv, 1) == "John", "getField index 1 = John");
    check(getField(csv, 2) == "Smith", "getField index 2 = Smith");
    check(getField(csv, 3) == "john@email.com", "getField index 3 = email");
    check(getField(csv, 4) == "20", "getField index 4 = 20");
    check(getField(csv, 5) == "", "getField index 5 = '' (out of range)");
    check(getField(csv, -1) == "", "getField index -1 = '' (negative)");

    std::string single = "onlyfield";
    check(getField(single, 0) == "onlyfield", "getField single field");
    check(getField(single, 1) == "", "getField single field, index 1 = ''");

    // ---- parseStudent Tests ----
    std::cout << "\n--- parseStudent Tests ---" << std::endl;

    StudentData s1 = parseStudent("A1,John,Smith,John1989@gmail.com,20,30,35,40,SECURITY");
    check(s1.studentID == "A1", "parseStudent: studentID = A1");
    check(s1.firstName == "John", "parseStudent: firstName = John");
    check(s1.lastName == "Smith", "parseStudent: lastName = Smith");
    check(s1.email == "John1989@gmail.com", "parseStudent: email correct");
    check(s1.age == 20, "parseStudent: age = 20");
    check(s1.daysInCourse[0] == 30, "parseStudent: days[0] = 30");
    check(s1.daysInCourse[1] == 35, "parseStudent: days[1] = 35");
    check(s1.daysInCourse[2] == 40, "parseStudent: days[2] = 40");
    check(s1.degreeProgram == DegreeProgram::SECURITY, "parseStudent: program = SECURITY");

    StudentData s2 = parseStudent("A2,Suzan,Erickson,Erickson_1990@gmailcom,19,50,30,40,NETWORK");
    check(s2.studentID == "A2", "parseStudent2: studentID = A2");
    check(s2.firstName == "Suzan", "parseStudent2: firstName = Suzan");
    check(s2.age == 19, "parseStudent2: age = 19");
    check(s2.daysInCourse[0] == 50, "parseStudent2: days[0] = 50");
    check(s2.degreeProgram == DegreeProgram::NETWORK, "parseStudent2: program = NETWORK");

    StudentData s3 = parseStudent("A3,Jack,Napoli,The_lawyer99yahoo.com,19,20,40,33,SOFTWARE");
    check(s3.degreeProgram == DegreeProgram::SOFTWARE, "parseStudent3: program = SOFTWARE");
    check(s3.daysInCourse[2] == 33, "parseStudent3: days[2] = 33");

    // ---- isValidEmail Tests ----
    std::cout << "\n--- isValidEmail Tests ---" << std::endl;

    check(isValidEmail("john@gmail.com") == true, "valid: john@gmail.com");
    check(isValidEmail("Erin.black@comcast.net") == true, "valid: Erin.black@comcast.net");
    check(isValidEmail("John1989@gm ail.com") == false, "invalid: space in email");
    check(isValidEmail("Erickson_1990@gmailcom") == false, "invalid: no dot");
    check(isValidEmail("The_lawyer99yahoo.com") == false, "invalid: no @ sign");
    check(isValidEmail("plain") == false, "invalid: no @ or dot");
    check(isValidEmail("@.") == true, "edge case: minimal valid");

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
