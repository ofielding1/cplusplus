#include <iostream>
#include <string>
#include <cctype>

// ================================================================
// Lab 1a: Boolean Logic & Conditions (Reinforcement)
// ================================================================
// This lab focuses on writing correct boolean expressions.
// You'll practice De Morgan's Law and complex condition logic.
//
// KEY CONCEPT - De Morgan's Law:
//   NOT (A AND B)  =  (NOT A) OR (NOT B)
//   NOT (A OR B)   =  (NOT A) AND (NOT B)
//
// COMMON TRAP:
//   To check "x is NOT a vowel", you need:
//     x != 'a' && x != 'e' && x != 'i' && x != 'o' && x != 'u'
//   NOT:
//     x != 'a' || x != 'e' || ...  (WRONG - always true!)
// ================================================================


// ============================================================
// TODO 1: isValidPassword
// ============================================================
// A valid password must meet ALL THREE conditions:
//   1. Length >= 8 characters
//   2. Contains at least one digit (0-9)
//   3. Contains at least one uppercase letter (A-Z)
//
// Think: What operator connects conditions that ALL must be true?
//
// Examples:
//   "Password1" -> true  (length 9, has '1', has 'P')
//   "password1" -> false (no uppercase)
//   "PASSWORD"  -> false (no digit)
//   "Pass1"     -> false (length < 8)
//
// Hints:
//   - Use std::isdigit(c) to check if c is a digit
//   - Use std::isupper(c) to check if c is uppercase
//   - You'll need to loop through the string to find digits/uppercase
//
// Return type: bool
// Parameter: const std::string& password
// Write the ENTIRE function below:
bool isValidPassword(const std::string& password) {
    bool lengthReq = false;
    bool hasUpperCaseLetter = false;
    bool hasDigit = false;

    if(password.length() >= 8){
        lengthReq = true;
    }
    for(size_t i = 0; i < password.length(); i++) {
        if(std::isdigit(password[i])){
            hasDigit = true;
        }
        if(std::isupper(password[i])){
            hasUpperCaseLetter = true;
        }
    }
    if(lengthReq && hasDigit && hasUpperCaseLetter) {
        return true;
    } else { 
        return false;
    }

}



// ============================================================
// TODO 2: isVowel
// ============================================================
// Return true if the character is a vowel (a, e, i, o, u).
// Case-insensitive (both 'A' and 'a' are vowels).
//
// BE CAREFUL: Write this using positive logic (IS a vowel),
// not negative logic (is NOT a consonant). The negative version
// is a trap that's easy to get wrong!
//
// Examples:
//   'a' -> true
//   'E' -> true
//   'b' -> false
//   'Z' -> false
//   '1' -> false
//
// Hints:
//   - Convert to lowercase first with std::tolower(c)
//   - Use || to check if it matches ANY vowel
//
// Return type: bool
// Parameter: char c
// Write the ENTIRE function below:
bool isVowel(char c) {
    c = std::tolower(c);
    if(c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
        return true;
    }
    return false;
}



// ============================================================
// TODO 3: isLeapYear
// ============================================================
// A year is a leap year if:
//   - Divisible by 4 AND
//   - (NOT divisible by 100 OR divisible by 400)
//
// In other words:
//   - Divisible by 400 -> leap year
//   - Divisible by 100 but not 400 -> NOT a leap year
//   - Divisible by 4 but not 100 -> leap year
//   - Not divisible by 4 -> NOT a leap year
//
// Hint: Use % (modulo) to check divisibility. x % 4 == 0 means divisible by 4.
//
// Return type: bool
// Parameter: int year
// Write the ENTIRE function below:
bool isLeapYear(int year) {

    if(year % 400 == 0) {
        return true;
    }
    if(year % 100 == 0 && year % 400 != 0) {
        return false;
    }
    if(year % 4 == 0 && year % 100 != 0) {
        return true;
    }
    return false;

}


// ============================================================
// TODO 4: canRide
// ============================================================
// A person can ride the roller coaster if:
//   - Height >= 48 inches, OR
//   - Age >= 12 AND height >= 42 inches
//
// Think about operator precedence! AND binds tighter than OR.
// Use parentheses to make your intent clear.
//
// Examples:
//   height=50, age=8  -> true  (tall enough regardless of age)
//   height=45, age=14 -> true  (old enough AND meets lower height)
//   height=45, age=10 -> false (not tall enough, and too young for exception)
//   height=40, age=15 -> false (too short even with age exception)
//
// Return type: bool
// Parameters: int height, int age
// Write the ENTIRE function below:
bool canRide(int height, int age) {
    return height >= 48 || (age >= 12 && height >= 42); 
}



// ============================================================
// TODO 5: isValidTriangle
// ============================================================
// Three sides form a valid triangle if:
//   1. All sides are positive (> 0), AND
//   2. The sum of any two sides is greater than the third
//      (a + b > c) AND (a + c > b) AND (b + c > a)
//
// Examples:
//   3, 4, 5 -> true  (classic right triangle)
//   1, 1, 1 -> true  (equilateral)
//   1, 2, 3 -> false (1 + 2 = 3, not greater than)
//   1, 1, 3 -> false (1 + 1 = 2, not > 3)
//   0, 4, 5 -> false (side is not positive)
//  -1, 2, 2 -> false (negative side)
//
// Hint: This requires checking MULTIPLE conditions that ALL must be true.
//
// Return type: bool
// Parameters: int a, int b, int c
// Write the ENTIRE function below:
bool isValidTriangle(int a, int b, int c) {
    bool allPositive = a > 0 && b > 0 && c > 0;
    bool sideSumCorrect = (a+b>c) && (a+c>b) && (b+c>a);
    return sideSumCorrect && allPositive;
}

// ============================================================
// TODO 6: isInRange
// ============================================================
// Check if a value is within a range.
// If inclusive is true:  min <= val <= max
// If inclusive is false: min < val < max
//
// Examples:
//   val=5, min=1, max=10, inclusive=true  -> true  (5 is in [1,10])
//   val=1, min=1, max=10, inclusive=true  -> true  (1 is in [1,10], boundary included)
//   val=1, min=1, max=10, inclusive=false -> false (1 is NOT in (1,10), boundary excluded)
//   val=10, min=1, max=10, inclusive=false -> false (10 excluded)
//   val=5, min=1, max=10, inclusive=false -> true  (5 is in (1,10))
//
// Hint: Use an if/else or the ternary operator based on inclusive flag.
//
// Return type: bool
// Parameters: int val, int min, int max, bool inclusive
// Write the ENTIRE function below:

bool isInRange(int val, int min, int max, bool inclusive){
    if(inclusive){
        return (val >= min && val <= max);
    }
    return val > min && val < max; 
}


// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 1a: Boolean Logic ===" << std::endl;
    std::cout << std::endl;

    // Test isValidPassword
    std::cout << "--- isValidPassword ---" << std::endl;
    std::cout << "Password1: " << (isValidPassword("Password1") ? "valid" : "invalid") << std::endl;
    std::cout << "password1: " << (isValidPassword("password1") ? "valid" : "invalid") << std::endl;
    std::cout << "PASSWORD: " << (isValidPassword("PASSWORD") ? "valid" : "invalid") << std::endl;
    std::cout << std::endl;
    // Test isVowel
    std::cout << "--- isVowel ---" << std::endl;
    std::cout << "'a': " << (isVowel('a') ? "vowel" : "not vowel") << std::endl;
    std::cout << "'B': " << (isVowel('B') ? "vowel" : "not vowel") << std::endl;
    std::cout << std::endl;

    // Test isLeapYear
    std::cout << "--- isLeapYear ---" << std::endl;
    std::cout << "2000: " << (isLeapYear(2000) ? "leap" : "not leap") << std::endl;
    std::cout << "1900: " << (isLeapYear(1900) ? "leap" : "not leap") << std::endl;
    std::cout << "2024: " << (isLeapYear(2024) ? "leap" : "not leap") << std::endl;
    std::cout << std::endl;
    // Test canRide
    std::cout << "--- canRide ---" << std::endl;
    std::cout << "height=50, age=8: " << (canRide(50, 8) ? "can ride" : "cannot ride") << std::endl;
    std::cout << "height=45, age=14: " << (canRide(45, 14) ? "can ride" : "cannot ride") << std::endl;
    std::cout << std::endl;

    // Test isValidTriangle
    std::cout << "--- isValidTriangle ---" << std::endl;
    std::cout << "3,4,5: " << (isValidTriangle(3, 4, 5) ? "valid" : "invalid") << std::endl;
    std::cout << "1,2,3: " << (isValidTriangle(1, 2, 3) ? "valid" : "invalid") << std::endl;
    std::cout << std::endl;

    // Test isInRange
    std::cout << "--- isInRange ---" << std::endl;
    std::cout << "5 in [1,10]: " << (isInRange(5, 1, 10, true) ? "yes" : "no") << std::endl;
    std::cout << "1 in (1,10): " << (isInRange(1, 1, 10, false) ? "yes" : "no") << std::endl;
    return 0;
}
#endif
