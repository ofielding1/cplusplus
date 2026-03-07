#include <iostream>
#include "Animal.h"
#include "Calculator.h"

// ============================================================
// Lab 15: Header & Source Files
// ============================================================
// This lab is DIFFERENT — you're working with multiple files!
//
// Files to complete:
//   Animal.cpp    — implement methods declared in Animal.h
//   Calculator.h  — write the header file from scratch
//   Calculator.cpp — implement methods declared in Calculator.h
//
// Animal.h is provided for you as an example to study.
//
// Compile with:
//   g++ -Wall -Wextra -std=c++17 -o TestRunner.exe TestRunner.cpp Animal.cpp Calculator.cpp
//
// NOTE: You must list ALL .cpp files (except headers — they're #included)
// ============================================================

#ifndef TESTING
int main() {
    std::cout << "=== Lab 15: Header & Source Files ===" << std::endl;

    // Uncomment as you implement:

    // --- Animal ---
    // Animal a1;
    // std::cout << "Default animal: " << a1.getName() << std::endl;
    // Animal a2("Buddy", "Woof", 3);
    // a2.print();
    // std::cout << a2.speak() << std::endl;

    // --- Calculator ---
    // Calculator calc;
    // calc.add(10);
    // calc.subtract(3);
    // std::cout << "10 - 3 = " << calc.getResult() << std::endl;
    // calc.multiply(4);
    // std::cout << "* 4 = " << calc.getResult() << std::endl;
    // calc.divide(2);
    // std::cout << "/ 2 = " << calc.getResult() << std::endl;
    // calc.clear();
    // std::cout << "clear: " << calc.getResult() << std::endl;

    std::cout << "\nUncomment test code as you implement!" << std::endl;
    return 0;
}
#endif
