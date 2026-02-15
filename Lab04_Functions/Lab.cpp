#include <iostream>
#include <string>
#include <vector>

// Lab 4: Functions & Overloading
//
// In this lab, you'll learn how to define and call functions in C++.
// You'll practice default parameters, overloading, and pass-by-reference.

// ============================================================
// TODO 1: square
// ============================================================
// Write a function that returns the square of an integer.
// Example: square(5) returns 25
//
// Signature: int square(int n)

int square(int n) {
    // Write your code here:
    return n*n;
}

// ============================================================
// TODO 2: calculateArea
// ============================================================
// Write a function that calculates the area of a rectangle.
// Takes width and height as doubles, returns area as double.
//
// Signature: double calculateArea(double width, double height)

double calculateArea(double width, double height) {
    return width * height;
}

// ============================================================
// TODO 3: greet (with default parameter)
// ============================================================
// Write a function that returns a greeting string.
// - If name is provided: return "Hello, <name>!"
// - If no name provided: return "Hello, World!"
//
// Use a DEFAULT PARAMETER: std::string name = "World"
// This is something Java doesn't have!
//
// Signature: std::string greet(std::string name = "World")

std::string greet(std::string name = "World") {
    return "Hello, " + name + "!";
}

// ============================================================
// TODO 4: add (function overloading - two ints)
// ============================================================
// Write a function that adds two integers.
// This is the first of THREE overloaded "add" functions!
//
// Signature: int add(int a, int b)

int add(int a, int b) {
    return a+b;
}

// ============================================================
// TODO 5: add (function overloading - three ints)
// ============================================================
// Write a function that adds THREE integers.
// Same name as TODO 4, but different parameters = overloading!
//
// Signature: int add(int a, int b, int c)

int add(int a, int b, int c) {
    return a+b+c;
}

// ============================================================
// TODO 6: add (function overloading - two doubles)
// ============================================================
// Write a function that adds two doubles.
// Same name, but different TYPE = overloading!
//
// Signature: double add(double a, double b)

double add(double a, double b) {
    return a+b;
}

// ============================================================
// TODO 7: doubleValue (pass by reference)
// ============================================================
// Write a function that DOUBLES the value of its parameter.
// Use pass-by-reference so you modify the original variable!
//
// Return type: void
// Parameter: int& num  (reference to int)
//
// Example:
//   int x = 5;
//   doubleValue(x);  // x is now 10
//
// The & means "reference" - you're modifying the original!
// Write the ENTIRE function below (signature + body):
void doubleValue(int& a){
   a = a*2;
}


// ============================================================
// TODO 8: swapValues (pass by reference)
// ============================================================
// Write a function that swaps two integers.
// Both parameters must be references!
//
// Return type: void
// Parameters: int& x, int& y  (two references to int)
//
// Example:
//   int a = 10, b = 20;
//   swapValues(a, b);  // a is now 20, b is now 10
//
// Hint: You'll need a temporary variable
// Write the ENTIRE function below (signature + body):
void swapValues(int& a, int& b){
    int temp = a;
    a = b;
    b = temp;
}



// ============================================================
// TODO 9: getLength (const reference)
// ============================================================
// Write a function that returns the length of a string.
// Use CONST REFERENCE because:
// - Reference (&): avoids copying the string (efficient)
// - Const: promises we won't modify it
//
// Return type: int
// Parameter: const std::string& text
//
// Hint: use text.length() or text.size()
// Write the ENTIRE function below (signature + body):
int getLength(const std::string& a){
    return a.length();
}



// ============================================================
// TODO 10: getMinMax (multiple "returns" via reference)
// ============================================================
// Write a function that finds both min and max in a vector.
// Since C++ functions can only return ONE value, we use
// reference parameters to "return" multiple values.
//
// Return type: void
// Parameters:
//   - const std::vector<int>& numbers  (read-only input)
//   - int& min  (output - you write to this)
//   - int& max  (output - you write to this)
//
// Assume numbers has at least one element.
// Write the ENTIRE function below (signature + body):
void getMinMax(const std::vector<int>& numbers, int& min, int& max){
    min = numbers[0];
    max = numbers[0];
    for(int num:numbers){
        if(num < min){min = num;}
        if(num > max){max = num;}
    }

}


// ============================================================
// Main function - demonstrates your implementations
// ============================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 4: Functions & Overloading ===\n" << std::endl;

    // TODO 1: Test square
    std::cout << "TODO 1 - square:" << std::endl;
    std::cout << "  square(5) = " << square(5) << std::endl;
    std::cout << "  square(12) = " << square(12) << std::endl;

    // TODO 2: Test calculateArea
    std::cout << "\nTODO 2 - calculateArea:" << std::endl;
    std::cout << "  calculateArea(4.0, 5.0) = " << calculateArea(4.0, 5.0) << std::endl;

    // TODO 3: Test greet with default parameter
    std::cout << "\nTODO 3 - greet:" << std::endl;
    std::cout << "  greet() = " << greet() << std::endl;
    std::cout << "  greet(\"Alice\") = " << greet("Alice") << std::endl;

    // TODO 4, 5, 6: Test overloaded add functions
    std::cout << "\nTODO 4, 5, 6 - add (overloaded):" << std::endl;
    std::cout << "  add(2, 3) = " << add(2, 3) << std::endl;
    std::cout << "  add(1, 2, 3) = " << add(1, 2, 3) << std::endl;
    std::cout << "  add(1.5, 2.5) = " << add(1.5, 2.5) << std::endl;

    // TODO 7: Test doubleValue
    std::cout << "\nTODO 7 - doubleValue:" << std::endl;
    int num = 5;
    std::cout << "  Before: num = " << num << std::endl;
    doubleValue(num);
    std::cout << "  After:  num = " << num << std::endl;

    // TODO 8: Test swapValues
    std::cout << "\nTODO 8 - swapValues:" << std::endl;
    int a = 10, b = 20;
    std::cout << "  Before: a = " << a << ", b = " << b << std::endl;
    swapValues(a, b);
    std::cout << "  After:  a = " << a << ", b = " << b << std::endl;

    // TODO 9: Test getLength
    std::cout << "\nTODO 9 - getLength:" << std::endl;
    std::cout << "  getLength(\"Hello\") = " << getLength("Hello") << std::endl;
    std::cout << "  getLength(\"C++ is fun!\") = " << getLength("C++ is fun!") << std::endl;

    // TODO 10: Test getMinMax
    std::cout << "\nTODO 10 - getMinMax:" << std::endl;
    std::vector<int> values = {3, 7, 1, 9, 4, 6};
    int minVal, maxVal;
    getMinMax(values, minVal, maxVal);
    std::cout << "  Values: {3, 7, 1, 9, 4, 6}" << std::endl;
    std::cout << "  Min: " << minVal << ", Max: " << maxVal << std::endl;

    return 0;
}
#endif
