#include <iostream>
#include <string>
#include <vector>

// Lab 3: Control Flow & Loops
//
// In this lab, you'll implement functions that use control flow structures.
// Each TODO asks you to complete a function - the tests will call these functions!

// ============================================================
// TODO 1: getGrade
// ============================================================
// Return the letter grade based on a numeric score:
// - score >= 90 -> return "A"
// - score >= 80 -> return "B"
// - score >= 70 -> return "C"
// - score >= 60 -> return "D"
// - otherwise   -> return "F"

std::string getGrade(int score) {
    if (score >= 90) {
        return "A";
    } else if (score >= 80) {
        return "B";
    } else if (score >= 70) {
        return "C";
    } else if (score >= 60) {
        return "D";
    } else {
        return "F";
    }
}

// ============================================================
// TODO 2: isLoanApproved
// ============================================================
// Return true if BOTH conditions are met:
// - age >= 18 AND salary >= 30000
// Otherwise return false.
//
// Use the && operator!

bool isLoanApproved(int age, int salary) {
    // Write your code here:
    if(age >= 18 && salary >= 30000) {
        return true;
    }
    return false;

}

// ============================================================
// TODO 3: getMenuResponse
// ============================================================
// Use a switch statement to return the appropriate response:
// - 'A' -> return "Starting new game..."
// - 'B' -> return "Loading saved game..."
// - 'C' -> return "Opening settings..."
// - 'Q' -> return "Goodbye!"
// - any other char -> return "Invalid choice"
//
// Don't forget break statements!

std::string getMenuResponse(char choice) {
    // Write your code here:
    switch(choice) {
        case('A'):
            return "Starting new game...";
            break;
        case('B'):
            return "Loading saved game...";
            break;
        case('C'):
            return "Opening settings...";
            break;
        case('Q'):
            return "Goodbye!";
            break;
        default:
            return "Invalid choice";

    }

}

// ============================================================
// TODO 4: getNumbersOneToFive
// ============================================================
// Use a for loop to fill a vector with numbers 1, 2, 3, 4, 5
// and return it.
//
// Hint: Create an empty vector, use push_back() in a loop

std::vector<int> getNumbersOneToFive() {
    std::vector<int> result;
    // Write your code here:
    for(int i = 1; i <= 5; i++){
        result.push_back(i);
    }

    return result;
}

// ============================================================
// TODO 5: getEvenNumbers
// ============================================================
// Use a for loop to fill a vector with even numbers from 2 to 10
// (2, 4, 6, 8, 10) and return it.
//
// Hint: Use i += 2 as your increment

std::vector<int> getEvenNumbers() {
    std::vector<int> result;
    // Write your code here:
    for(int i = 2; i <= 10; i+=2){
        result.push_back(i);
    }

    return result;
}

// ============================================================
// TODO 6: getCountdown
// ============================================================
// Use a WHILE loop to fill a vector with countdown: 5, 4, 3, 2, 1
// and return it.
//
// Start with countdown = 5, loop while countdown > 0

std::vector<int> getCountdown() {
    std::vector<int> result;
    // Write your code here:
    int i = 5;
    while(i > 0){
        result.push_back(i);
        i--;

    }

    return result;
}

// ============================================================
// TODO 7: getAttempts
// ============================================================
// Use a DO-WHILE loop to fill a vector with attempt numbers: 1, 2, 3
// and return it.
//
// Start with attempts = 0, increment first, then add to vector,
// continue while attempts < 3
//
// Remember: do-while always executes at least once!

std::vector<int> getAttempts() {
    std::vector<int> result;
    // Write your code here:
    int i = 0;
    do {
        result.push_back(i+1);
        i++;
    } while (i < 3);

    return result;
}

// ============================================================
// TODO 8: uppercaseFruits
// ============================================================
// Use a RANGE-BASED FOR LOOP to create uppercase versions of fruits.
// Given: {"apple", "banana", "cherry"}
// Return: {"APPLE", "BANANA", "CHERRY"}
//
// Hint: To uppercase a string, loop through each char and use:
//   char upper = std::toupper(c);
//
// Syntax for range-based for:
//   for (const auto& item : collection) { ... }

std::vector<std::string> uppercaseFruits(const std::vector<std::string>& fruits) {
    std::vector<std::string> result;
    // Write your code here:
    for(const auto& fruit : fruits){
        std::string upperCaseVersion;
        for(char c : fruit) {
            upperCaseVersion += std::toupper(c);
        }
        result.push_back(upperCaseVersion);
    }
    return result;
}

// ============================================================
// TODO 9: multiplicationTable
// ============================================================
// Use NESTED FOR LOOPS to create a 3x3 multiplication table.
// Return a vector of vectors:
// { {1, 2, 3}, {2, 4, 6}, {3, 6, 9} }
//
// Outer loop: i from 1 to 3 (rows)
// Inner loop: j from 1 to 3 (columns)
// Each cell = i * j

std::vector<std::vector<int>> multiplicationTable() {
    std::vector<std::vector<int>> result;
    // Write your code here:
    
    for(int i = 1; i <= 3; i++){
        std::vector<int> row;
        for(int j = 1; j <= 3; j++){
            row.push_back(i*j);
        }
        result.push_back(row);
    }
    return result;
}

// ============================================================
// TODO 10: filterWithBreakContinue
// ============================================================
// Use a for loop from 1 to 10 with:
// - CONTINUE to skip the number 5
// - BREAK to stop when reaching 8 (don't include 8)
//
// Return the collected numbers: {1, 2, 3, 4, 6, 7}

std::vector<int> filterWithBreakContinue() {
    std::vector<int> result;
    // Write your code here:
    for(int i = 1; i <= 10;i++){
        if(i == 5){
            continue;
        }
        if(i == 8){
            break;
        }
        result.push_back(i);
    }
    return result;
}


// ============================================================
// Main function - demonstrates your implementations
// ============================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 3: Control Flow & Loops ===\n" << std::endl;

    // TODO 1: Test getGrade
    std::cout << "TODO 1 - getGrade:" << std::endl;
    std::cout << "  Score 85 -> Grade: " << getGrade(85) << std::endl;
    std::cout << "  Score 92 -> Grade: " << getGrade(92) << std::endl;
    std::cout << "  Score 55 -> Grade: " << getGrade(55) << std::endl;

    // TODO 2: Test isLoanApproved
    std::cout << "\nTODO 2 - isLoanApproved:" << std::endl;
    std::cout << "  Age 25, Salary 50000 -> " << (isLoanApproved(25, 50000) ? "Approved" : "Denied") << std::endl;
    std::cout << "  Age 17, Salary 50000 -> " << (isLoanApproved(17, 50000) ? "Approved" : "Denied") << std::endl;

    // TODO 3: Test getMenuResponse
    std::cout << "\nTODO 3 - getMenuResponse:" << std::endl;
    std::cout << "  Choice 'B' -> " << getMenuResponse('B') << std::endl;
    std::cout << "  Choice 'Q' -> " << getMenuResponse('Q') << std::endl;

    // TODO 4: Test getNumbersOneToFive
    std::cout << "\nTODO 4 - getNumbersOneToFive:" << std::endl;
    std::cout << "  Numbers: ";
    for (int n : getNumbersOneToFive()) std::cout << n << " ";
    std::cout << std::endl;

    // TODO 5: Test getEvenNumbers
    std::cout << "\nTODO 5 - getEvenNumbers:" << std::endl;
    std::cout << "  Evens: ";
    for (int n : getEvenNumbers()) std::cout << n << " ";
    std::cout << std::endl;

    // TODO 6: Test getCountdown
    std::cout << "\nTODO 6 - getCountdown:" << std::endl;
    std::cout << "  Countdown: ";
    for (int n : getCountdown()) std::cout << n << " ";
    std::cout << std::endl;

    // TODO 7: Test getAttempts
    std::cout << "\nTODO 7 - getAttempts:" << std::endl;
    std::cout << "  Attempts: ";
    for (int n : getAttempts()) std::cout << n << " ";
    std::cout << std::endl;

    // TODO 8: Test uppercaseFruits
    std::cout << "\nTODO 8 - uppercaseFruits:" << std::endl;
    std::vector<std::string> fruits = {"apple", "banana", "cherry"};
    std::cout << "  Uppercase: ";
    for (const auto& f : uppercaseFruits(fruits)) std::cout << f << " ";
    std::cout << std::endl;

    // TODO 9: Test multiplicationTable
    std::cout << "\nTODO 9 - multiplicationTable:" << std::endl;
    auto table = multiplicationTable();
    for (const auto& row : table) {
        std::cout << "  ";
        for (int val : row) std::cout << val << " ";
        std::cout << std::endl;
    }

    // TODO 10: Test filterWithBreakContinue
    std::cout << "\nTODO 10 - filterWithBreakContinue:" << std::endl;
    std::cout << "  Filtered: ";
    for (int n : filterWithBreakContinue()) std::cout << n << " ";
    std::cout << std::endl;

    return 0;
}
#endif
