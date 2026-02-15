#include <iostream>
#include <string>

// Lab 2: Variables & Types
//
// In this lab, you'll learn about C++'s type system and how it differs from Java.
// Key topics: int, double, char, bool, sizeof, const, auto

int main() {
    // ============================================================
    // TODO 1: Create variables of different types
    // ============================================================
    // Create the following variables:
    // - int age = 25
    // - double price = 19.99
    // - char grade = 'A'
    // - bool isPassing = true
    //
    // Then print each one with a label:
    // Age: 25
    // Price: 19.99
    // Grade: A
    // Is Passing: 1  (booleans print as 0 or 1)

    // Write your code here:
    int age = 25;
    double price = 19.99;
    char grade = 'A';
    bool isPassing = true;

    std::cout << "Age: " << age << "\n";
    std::cout << "Price: " << price << "\n";
    std::cout << "Grade: " << grade << "\n";
    std::cout << "Is Passing: " << isPassing;




    // ============================================================
    // TODO 2: Using sizeof to check type sizes
    // ============================================================
    // The sizeof operator tells you how many bytes a type uses.
    // This is important in C++ because types have fixed sizes!
    //
    // Print the size of these types:
    // sizeof(int)
    // sizeof(double)
    // sizeof(char)
    // sizeof(bool)
    //
    // Example: std::cout << "Size of int: " << sizeof(int) << " bytes" << std::endl;
    //
    // Note: In Java, int is always 4 bytes. In C++, int size can vary by platform,
    // but is usually 4 bytes on modern systems.

    // Write your code here:
    std::cout << "Size of int: " << sizeof(int) << " bytes" << std::endl;
    std::cout << "Size of double: " << sizeof(double) << " bytes" << std::endl;
    std::cout << "Size of char: " << sizeof(char) << " bytes" << std::endl;
    std::cout << "Size of bool: " << sizeof(bool) << " bytes" << std::endl;




    // ============================================================
    // TODO 3: const keyword - immutable variables
    // ============================================================
    // In C++, 'const' makes a variable immutable (can't be changed).
    // Similar to 'final' in Java, but more powerful!
    //
    // Create these const variables:
    const double PI = 3.14159;
    const int MAX_SCORE = 100;
    //
    // Then print them:
    // PI: 3.14159
    // Max Score: 100
    //
    // Try uncommenting this line to see what happens:
    // PI = 3.14;  // ERROR! Can't modify const variable

    // Write your code here:

    std::cout << PI << std::endl;
    std::cout << MAX_SCORE << std::endl;



    // ============================================================
    // TODO 4: Type inference with auto
    // ============================================================
    // C++11 introduced 'auto' for automatic type deduction.
    // The compiler figures out the type for you!
    //
    // Create variables using auto:
    auto number = 42;           // Compiler deduces: int
    auto decimal = 3.14;        // Compiler deduces: double
    auto letter = 'X';          // Compiler deduces: char
    auto message = "Hello!";    // Compiler deduces: const char* (C-string)
    //
    // Print each with its value and what you think the type is (as a comment)

    // Write your code here:

    std::cout << number << std::endl;
    std::cout << decimal << std::endl;
    std::cout << letter << std::endl;
    std::cout << message << std::endl;



    // ============================================================
    // TODO 5: Integer overflow demonstration
    // ============================================================
    // C++ doesn't have automatic bounds checking like Java's BigInteger.
    // If a number gets too big, it wraps around!
    //
    // Create a char variable (char is 1 byte, range: -128 to 127)
    // char smallNumber = 127;
    //
    // Try adding 1 to it:
    // smallNumber = smallNumber + 1;
    //
    // Print the result. What do you think will happen?
    // (Hint: It won't be 128!)

    // Write your code here:
    char smallNumber = 127;
    smallNumber = smallNumber + 1;
    std::cout << smallNumber << std::endl; 




    // ============================================================
    // TODO 6: Type casting
    // ============================================================
    // C++ has several ways to cast (convert) between types.
    //
    // Create these variables:
    double precise = 9.99;
    int rounded = (int)precise;  // C-style cast
    int alsoRounded = static_cast<int>(precise);  // C++ style (preferred!)
    //
    // Print both the original and casted values:
    // Precise: 9.99
    // Rounded (C-style): 9
    // Rounded (static_cast): 9
    //
    // Note: static_cast is safer and more explicit than C-style casts

    // Write your code here:

    std::cout << rounded << std::endl;
    std::cout << alsoRounded << std::endl;



    return 0;
}
