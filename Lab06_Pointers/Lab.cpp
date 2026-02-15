#include <iostream>
#include <string>

// ================================================================
// Lab 6: Introduction to Pointers
// ================================================================
// Pointers are variables that store MEMORY ADDRESSES.
// This is the biggest difference between C++ and Java.
//
// KEY SYNTAX:
//   int* ptr;       // Declare a pointer to int
//   ptr = &x;       // & = "address of" - get x's address
//   *ptr = 10;      // * = "dereference" - access value AT the address
//   ptr = nullptr;  // null pointer (like null in Java)
//
// JAVA COMPARISON:
//   In Java, ALL objects are accessed through references (hidden pointers).
//   In C++, you choose: value, reference, or pointer.
//
// THINK OF IT LIKE:
//   int x = 42;     // x is a box containing 42
//   int* ptr = &x;  // ptr is a box containing the ADDRESS of x's box
//   *ptr = 99;      // Go to the address in ptr, change what's there to 99
//                    // Now x == 99!
// ================================================================

// ============================================================
// TODO 1: getValueAt
// ============================================================
// Given a pointer to an int, return the value it points to.
// This is the most basic pointer operation: DEREFERENCING.
//
// Examples:
//   int x = 42;
//   getValueAt(&x) -> 42
//
//   int y = -5;
//   getValueAt(&y) -> -5
//
// KEY CONCEPT:
//   * (dereference operator) "follows" the pointer to get the value.
//   If ptr holds the address 0x1000, then *ptr gets the value AT 0x1000.
//
// Hint: Use the * operator on the pointer to get the value.
//
// Return type: int
// Parameter: const int* ptr
// Write the ENTIRE function below:
int getValueAt(const int* ptr) {
    return *ptr;
}

// ============================================================
// TODO 2: setValueAt
// ============================================================
// Given a pointer to an int and a new value, SET the value
// at that memory address.
//
// Examples:
//   int x = 10;
//   setValueAt(&x, 99);
//   // Now x == 99
//
//   int y = 0;
//   setValueAt(&y, -5);
//   // Now y == -5
//
// KEY CONCEPT:
//   *ptr = value;  // Write to the address ptr points to
//
//   This is how C++ lets you modify variables "remotely" -
//   you don't need the variable itself, just its address!
//
// JAVA COMPARISON:
//   In Java, you can't change a primitive through a reference.
//   In C++, pointers let you modify ANY variable if you have its address.
//
// Hint: Dereference the pointer on the LEFT side of assignment.
//
// Return type: void
// Parameters: int* ptr, int value
// Write the ENTIRE function below:
void setValueAt(int* ptr, int value){
    *ptr = value; 
}

// ============================================================
// TODO 3: swapViaPointers
// ============================================================
// Swap the values of two integers using pointers.
//
// Examples:
//   int a = 10, b = 20;
//   swapViaPointers(&a, &b);
//   // Now a == 20, b == 10
//
//   int x = -1, y = 100;
//   swapViaPointers(&x, &y);
//   // Now x == 100, y == -1
//
// WHY POINTERS?
//   In Java, you CANNOT write a swap function for primitives.
//   In C++, pointers let you modify the caller's variables!
//
//   void javaStyleSwap(int a, int b) {
//       int temp = a;  // This swaps local COPIES
//       a = b;         // The originals are unchanged!
//       b = temp;      // Useless!
//   }
//
// Hint: You need a temporary variable to hold one value.
//       Use *a and *b to access the values at each pointer.
//       Classic pattern: temp = *a; *a = *b; *b = temp;
//
// Return type: void
// Parameters: int* a, int* b
// Write the ENTIRE function below:
void swapViaPointers(int* a, int* b){
    int temp = *a;
    *a = *b;
    *b = temp;

}

// ============================================================
// TODO 4: findLarger
// ============================================================
// Given pointers to two integers, return a POINTER to whichever
// is larger. If equal, return the first pointer.
//
// Examples:
//   int a = 10, b = 20;
//   int* result = findLarger(&a, &b);
//   // result points to b (20 > 10)
//   // *result == 20
//
//   int x = 5, y = 5;
//   int* result = findLarger(&x, &y);
//   // result points to x (equal, return first)
//
// KEY CONCEPT:
//   Functions can RETURN pointers! This lets you say
//   "here's WHERE the answer is" instead of "here's WHAT the answer is."
//
// Hint: Compare *a and *b to decide which value is larger.
//       Return the pointer (a or b), not the value (*a or *b).
//
// Return type: int*
// Parameters: int* a, int* b
// Write the ENTIRE function below:
int* findLarger(int* a, int* b){
    if(*a == *b){
        return a;
    }
    return *a > *b ? a : b;
}


// ============================================================
// TODO 5: offsetValue
// ============================================================
// Add an offset to the value at the pointer location.
//
// Examples:
//   int x = 10;
//   offsetValue(&x, 5);
//   // Now x == 15
//
//   int y = 100;
//   offsetValue(&y, -30);
//   // Now y == 70
//
//   int z = 0;
//   offsetValue(&z, 0);
//   // z still == 0
//
// Hint: Read the current value with *, add offset, write back with *.
//       Or use the shorthand: *ptr += offset;
//
// Return type: void
// Parameters: int* ptr, int offset
// Write the ENTIRE function below:
void offsetValue(int* ptr, int offset){
    *ptr += offset;
}


// ============================================================
// TODO 6: safeRead
// ============================================================
// Safely read the value at a pointer. If the pointer is nullptr,
// return the default value instead of crashing.
//
// Examples:
//   int x = 42;
//   safeRead(&x, -1) -> 42  (pointer is valid, return value)
//
//   safeRead(nullptr, -1) -> -1  (null pointer, return default)
//   safeRead(nullptr, 0)  -> 0   (null pointer, return default)
//
// KEY CONCEPT: nullptr
//   A pointer can point to "nothing" - this is nullptr.
//   Dereferencing nullptr (*ptr when ptr is nullptr) CRASHES your program!
//   Always check for nullptr before dereferencing.
//
// JAVA COMPARISON:
//   This is like checking for null before calling a method:
//   if (obj != null) { obj.doSomething(); }
//
// Hint: Check if ptr == nullptr first.
//       If null, return defaultVal.
//       If not null, dereference and return the value.
//
// Return type: int
// Parameters: const int* ptr, int defaultVal
// Write the ENTIRE function below:
int safeRead(const int* ptr, int defaultVal) {
    if(ptr != nullptr) {
        return *ptr;
    }
    return defaultVal;

}


// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 6: Introduction to Pointers ===" << std::endl;
    std::cout << std::endl;

    // Test getValueAt
    std::cout << "--- getValueAt ---" << std::endl;
    int val1 = 42;
    std::cout << "Value at &val1: " << getValueAt(&val1) << " (expected: 42)" << std::endl;

    // Test setValueAt
    std::cout << "--- setValueAt ---" << std::endl;
    int val2 = 10;
    setValueAt(&val2, 99);
    std::cout << "After setValueAt(&val2, 99): " << val2 << " (expected: 99)" << std::endl;

    // Test swapViaPointers
    std::cout << "--- swapViaPointers ---" << std::endl;
    int a = 10, b = 20;
    swapViaPointers(&a, &b);
    std::cout << "After swap: a=" << a << ", b=" << b << " (expected: a=20, b=10)" << std::endl;

    // Test findLarger
    std::cout << "--- findLarger ---" << std::endl;
    int x = 10, y = 20;
    int* larger = findLarger(&x, &y);
    std::cout << "Larger of 10, 20: " << *larger << " (expected: 20)" << std::endl;

    // Test offsetValue
    std::cout << "--- offsetValue ---" << std::endl;
    int z = 10;
    offsetValue(&z, 5);
    std::cout << "After offsetValue(&z, 5): " << z << " (expected: 15)" << std::endl;

    // Test safeRead
    std::cout << "--- safeRead ---" << std::endl;
    int w = 42;
    std::cout << "safeRead(&w, -1): " << safeRead(&w, -1) << " (expected: 42)" << std::endl;
    std::cout << "safeRead(nullptr, -1): " << safeRead(nullptr, -1) << " (expected: -1)" << std::endl;

    return 0;
}
#endif
