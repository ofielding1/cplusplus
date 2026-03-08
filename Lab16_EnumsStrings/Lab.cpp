#include <iostream>
#include <string>

// ============================================================
// PROVIDED: DegreeProgram enum
// ============================================================
// A common enum pattern in C++ projects.
enum class DegreeProgram { SECURITY, NETWORK, SOFTWARE };

// ============================================================
// TODO 1: degreeProgramToString
// ============================================================
// Convert a DegreeProgram enum value to its string representation.
//
// Examples:
//   degreeProgramToString(DegreeProgram::SECURITY) -> "SECURITY"
//   degreeProgramToString(DegreeProgram::NETWORK)  -> "NETWORK"
//   degreeProgramToString(DegreeProgram::SOFTWARE) -> "SOFTWARE"
//
// Java comparison:
//   In Java, enums have a built-in .name() method.
//   In C++, you write your own with a switch statement.
//
// Hint: Use a switch statement on dp with cases for each value.
//       Don't forget the default case — return "UNKNOWN".
//
// Return type: std::string
// Parameter: DegreeProgram dp
// Write the ENTIRE function below:
std::string degreeProgramToString(DegreeProgram dp) {
    switch(dp) {
        case DegreeProgram::SECURITY: return "SECURITY";
        case DegreeProgram::NETWORK: return "NETWORK";
        case DegreeProgram::SOFTWARE: return "SOFTWARE";
        default: return "UNKNOWN";
        }
    }
// ============================================================
// TODO 2: stringToDegreeProgram
// ============================================================
// Convert a string to the corresponding DegreeProgram enum value.
//
// Examples:
//   stringToDegreeProgram("SECURITY") -> DegreeProgram::SECURITY
//   stringToDegreeProgram("NETWORK")  -> DegreeProgram::NETWORK
//   stringToDegreeProgram("SOFTWARE") -> DegreeProgram::SOFTWARE
//   stringToDegreeProgram("UNKNOWN")  -> DegreeProgram::SOFTWARE (default)
//
// Hint: Use if/else if to compare the string.
//       Default to SOFTWARE if no match.
//
// Return type: DegreeProgram
// Parameter: const std::string& str
// Write the ENTIRE function below:
DegreeProgram stringToDegreeProgram(const std::string& str) {
    if(str == "SECURITY") return DegreeProgram::SECURITY;
    else if(str == "NETWORK") return DegreeProgram::NETWORK;
    else return DegreeProgram::SOFTWARE;
}


// ============================================================
// TODO 3: countChar
// ============================================================
// Count how many times a character appears in a string.
//
// Examples:
//   countChar("hello", 'l')  -> 2
//   countChar("hello", 'z')  -> 0
//   countChar("", 'a')       -> 0
//
// Hint: Loop through the string, increment counter when str[i] == c.
//
// Return type: int
// Parameters: const std::string& str, char c
// Write the ENTIRE function below:
int countChar(const std::string& str, char c) {
    int count = 0;
    for(char i : str) {
        if(c == i){
            count++;
        }
    }
    return count;
}


// ============================================================
// TODO 4: trim
// ============================================================
// Remove leading and trailing spaces from a string.
//
// Examples:
//   trim("  hello  ")  -> "hello"
//   trim("hello")      -> "hello"
//   trim("   ")        -> ""
//   trim("")           -> ""
//
// Hint: Use str.find_first_not_of(' ') and str.find_last_not_of(' ')
//       If find_first_not_of returns std::string::npos, the string is all spaces.
//       Otherwise, use substr(start, end - start + 1).
//
// Return type: std::string
// Parameter: const std::string& str
// Write the ENTIRE function below:
std::string trim(const std::string& str) {
    int start = str.find_first_not_of(' ');
    int end = str.find_last_not_of(' ');
    if(start == std::string::npos) return "";
    return str.substr(start, end-start+1);
}


// ============================================================
// TODO 5: getField
// ============================================================
// Given a comma-separated string, return the field at the given index.
//
// Examples:
//   getField("A1,John,Smith", 0) -> "A1"
//   getField("A1,John,Smith", 1) -> "John"
//   getField("A1,John,Smith", 2) -> "Smith"
//   getField("A1,John,Smith", 5) -> "" (out of range)
//
// This is the KEY function for parsing comma-separated data!
//
// Algorithm:
//   1. Start at position 0
//   2. For each field index from 0 to fieldIndex:
//      - Find the next comma with str.find(',', startPos)
//      - If this is the field we want, extract it with substr
//      - Otherwise, move startPos past the comma
//   3. If we run out of commas, the last field goes to end of string
//
// Hint:
//
// Return type: std::string
// Parameters: const std::string& str, int fieldIndex
std::string getField(const std::string& str, int fieldIndex) {
    size_t startPos = 0; 
    size_t endPos = 0;
    for(int i = 0; i <= fieldIndex; i++) {
        endPos = str.find(',', startPos);
        if(endPos == std::string::npos && i == fieldIndex){
            return str.substr(startPos);
        }
        if(endPos == std::string::npos && i != fieldIndex) {
            return "";
        }
        if(i == fieldIndex){
            return str.substr(startPos, endPos - startPos);
        }
        startPos = endPos + 1;
    }
    return "";
    
}

// ============================================================
// PROVIDED: StudentData struct
// ============================================================
// A struct to hold parsed student data.
struct StudentData {
    std::string studentID;
    std::string firstName;
    std::string lastName;
    std::string email;
    int age;
    int daysInCourse[3];
    DegreeProgram degreeProgram;
};

// ============================================================
// TODO 6: parseStudent
// ============================================================
// Parse a comma-separated string into a StudentData struct.
//
// Input format: "A1,John,Smith,John1989@gmail.com,20,30,35,40,SECURITY"
// Fields:        0   1     2          3             4  5  6  7     8
//
// Steps:
//   1. Use getField() to extract each field by index
//   2. Use std::stoi() to convert age and days to integers
//   3. Use stringToDegreeProgram() for the last field
//
// Example:
//   StudentData s = parseStudent("A1,John,Smith,John1989@gmail.com,20,30,35,40,SECURITY");
//   s.studentID  == "A1"
//   s.firstName  == "John"
//   s.lastName   == "Smith"
//   s.email      == "John1989@gmail.com"
//   s.age        == 20
//   s.daysInCourse[0] == 30
//   s.daysInCourse[1] == 35
//   s.daysInCourse[2] == 40
//   s.degreeProgram   == DegreeProgram::SECURITY
//
// Hint:
//   StudentData s;
//   s.studentID = getField(data, 0);
//   s.firstName = getField(data, 1);
//   ...
//   s.age = std::stoi(getField(data, 4));
//   ...
//
// Return type: StudentData
// Parameter: const std::string& data
// Write the ENTIRE function below:
StudentData parseStudent(const std::string& data) {
    StudentData s;
    s.studentID = getField(data, 0);
    s.firstName = getField(data, 1);
    s.lastName = getField(data, 2);
    s.email = getField(data, 3);
    s.age = std::stoi(getField(data, 4));
    s.daysInCourse[0] = std::stoi(getField(data,5));
    s.daysInCourse[1] = std::stoi(getField(data,6));
    s.daysInCourse[2] = std::stoi(getField(data,7));
    s.degreeProgram = stringToDegreeProgram(getField(data,8));
    return s;
}

// TODO 7: isValidEmail
// ============================================================
// Check if an email address is valid.
// A valid email must:
//   - Contain '@'
//   - Contain '.'
//   - NOT contain ' ' (space)
//
// A common email validation pattern.
//
// Examples:
//   isValidEmail("john@gmail.com")        -> true
//   isValidEmail("John1989@gm ail.com")   -> false (space)
//   isValidEmail("Erickson_1990@gmailcom") -> false (no dot)
//   isValidEmail("The_lawyer99yahoo.com") -> false (no @)
//
// Hint: Use str.find('@'), str.find('.'), str.find(' ')
//       Check against std::string::npos
//
// Return type: bool
// Parameter: const std::string& email
// Write the ENTIRE function below:
bool isValidEmail(const std::string& email){
    size_t findAt;
    size_t findPeriod;
    size_t findSpace;
    findAt = email.find('@');
    findPeriod = email.find('.');
    findSpace = email.find(' ');
    if(findAt == std::string::npos || findPeriod == std::string::npos || findSpace != std::string::npos) {
        return false;
    }
    return true;


}


// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 16: Enums & String Parsing ===" << std::endl;

    // Test enum conversion
    // std::cout << degreeProgramToString(DegreeProgram::SECURITY) << std::endl;
    // std::cout << degreeProgramToString(DegreeProgram::NETWORK) << std::endl;

    // Test getField
    // std::string data = "A1,John,Smith,john@email.com,20";
    // std::cout << "Field 0: " << getField(data, 0) << std::endl;
    // std::cout << "Field 1: " << getField(data, 1) << std::endl;
    // std::cout << "Field 2: " << getField(data, 2) << std::endl;

    // Test parseStudent
    // std::string studentStr = "A1,John,Smith,John1989@gm ail.com,20,30,35,40,SECURITY";
    // StudentData s = parseStudent(studentStr);
    // std::cout << "ID: " << s.studentID << std::endl;
    // std::cout << "Name: " << s.firstName << " " << s.lastName << std::endl;
    // std::cout << "Email: " << s.email << std::endl;
    // std::cout << "Age: " << s.age << std::endl;
    // std::cout << "Days: " << s.daysInCourse[0] << ", "
    //           << s.daysInCourse[1] << ", " << s.daysInCourse[2] << std::endl;
    // std::cout << "Program: " << degreeProgramToString(s.degreeProgram) << std::endl;

    // Test email validation
    // std::cout << "\nEmail validation:" << std::endl;
    // std::cout << "john@gmail.com: " << isValidEmail("john@gmail.com") << std::endl;
    // std::cout << "John1989@gm ail.com: " << isValidEmail("John1989@gm ail.com") << std::endl;

    std::cout << "\nUncomment test code as you implement!" << std::endl;
    return 0;
}
#endif
