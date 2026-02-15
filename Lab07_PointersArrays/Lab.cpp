#include <iostream>
#include <string>

// ================================================================
// Lab 7: Pointers & Arrays
// ================================================================
// In C++, arrays and pointers are deeply connected.
// An array name IS a pointer to its first element!
//
// KEY CONCEPTS:
//   int arr[5] = {10, 20, 30, 40, 50};
//   arr        == &arr[0]    // Array name = pointer to first element
//   *arr       == arr[0]     // Dereference = first element
//   *(arr + 1) == arr[1]     // Pointer arithmetic!
//   *(arr + i) == arr[i]     // This is what [] actually does
//
// POINTER ARITHMETIC:
//   ptr + 1  doesn't add 1 byte - it advances by sizeof(int) bytes!
//   If ptr points to arr[0], then (ptr + 3) points to arr[3].
//
// WHY THIS MATTERS:
//   When you pass an array to a function, you're really passing a POINTER.
//   The function receives the address, not a copy of the array.
//   That's why functions can modify arrays passed to them!
//
// JAVA COMPARISON:
//   Java arrays are objects on the heap, passed by reference automatically.
//   C++ arrays decay to pointers when passed to functions.
//   Same result, but C++ makes it explicit.
// ================================================================

// ============================================================
// TODO 1: sumArray
// ============================================================
// Sum all elements in an array using a pointer parameter.
//
// Examples:
//   int arr[] = {1, 2, 3, 4, 5};
//   sumArray(arr, 5)  -> 15
//
//   int arr2[] = {10};
//   sumArray(arr2, 1) -> 10
//
//   sumArray(arr, 0)  -> 0  (size is 0, nothing to sum)
//
// KEY CONCEPT:
//   You can access elements two ways:
//     arr[i]       // Array indexing (familiar)
//     *(arr + i)   // Pointer arithmetic (same thing!)
//
//   Either way works. Try both to understand the connection!
//
// Hint: Loop from 0 to size, add arr[i] (or *(arr + i)) to a running total.
//       Handle size == 0 (the loop just won't execute).
//
// Return type: int
// Parameters: const int* arr, int size
// Write the ENTIRE function below:
int sumArray(const int* arr, int size){
    if(size == 0){
        return 0;
    }
    int sum = 0;
    for(int i = 0; i < size; i++){
        sum += *(arr + i);
    }
    return sum;
}


// ============================================================
// TODO 2: findInArray
// ============================================================
// Search for a target value in an array.
// Return a POINTER to the first occurrence, or nullptr if not found.
//
// Examples:
//   int arr[] = {10, 20, 30, 40, 50};
//   findInArray(arr, 5, 30)  -> pointer to arr[2] (value 30)
//   findInArray(arr, 5, 99)  -> nullptr (not found)
//   findInArray(arr, 0, 10)  -> nullptr (empty array)
//
// KEY CONCEPT:
//   Returning a pointer lets the caller:
//   1. Check if the element was found (nullptr means no)
//   2. Know WHERE in the array it is
//   3. Modify it if needed (if not const)
//
// JAVA COMPARISON:
//   Java's indexOf returns an int index (-1 if not found).
//   C++ can return a pointer directly to the element!
//
// Hint: Loop through the array. When you find target,
//       return &arr[i] (or arr + i) - both give the address.
//       If loop ends without finding it, return nullptr.
//
// Return type: const int*
// Parameters: const int* arr, int size, int target
// Write the ENTIRE function below:
const int* findInArray(const int* arr, int size, int target){
    if(size == 0) {
        return nullptr;
    }
    for(int i = 0; i < size; i++) {
        if(*(arr + i) == target){
            return (arr+i);
        }
    }
    return nullptr;
}

// ============================================================
// TODO 3: reverseArray
// ============================================================
// Reverse an array in place using pointer arithmetic.
// Use two pointers: one at the start, one at the end.
//
// Examples:
//   int arr[] = {1, 2, 3, 4, 5};
//   reverseArray(arr, 5);
//   // arr is now {5, 4, 3, 2, 1}
//
//   int arr2[] = {1, 2};
//   reverseArray(arr2, 2);
//   // arr2 is now {2, 1}
//
//   reverseArray(arr, 0);  // empty, do nothing
//   reverseArray(arr, 1);  // single element, do nothing
//
// KEY CONCEPT:
//   Two-pointer technique with actual pointers:
//     int* left = arr;              // Points to first element
//     int* right = arr + size - 1;  // Points to last element
//     // Swap *left and *right, then move inward
//
// Hint: This is just like Lab 2a reverseInPlace, but using
//       pointer variables instead of integer indices.
//       Stop when left >= right.
//
// Return type: void
// Parameters: int* arr, int size
// Write the ENTIRE function below:
void reverseArray(int* arr, int size) {
    int* left = arr;
    int* right = arr + size - 1;

    while(left < right) {
        int temp = *left;
        *left = *right;
        *right = temp;
        left++;
        right--;
    }


}


// ============================================================
// TODO 4: copyArray
// ============================================================
// Copy all elements from source array to destination array.
// Assume dest has enough space to hold size elements.
//
// Examples:
//   int src[] = {1, 2, 3};
//   int dest[3];
//   copyArray(src, dest, 3);
//   // dest is now {1, 2, 3}
//
//   copyArray(src, dest, 0);  // size 0, nothing to copy
//
// KEY CONCEPT:
//   When you pass arrays to functions, you pass POINTERS.
//   The function can write to dest because it has the ADDRESS.
//   This is why arrays are "passed by reference" in C/C++.
//
// Hint: Loop from 0 to size, copy src[i] to dest[i].
//       Or use pointer arithmetic: *(dest + i) = *(src + i);
//
// Return type: void
// Parameters: const int* src, int* dest, int size
// Write the ENTIRE function below:
void copyArray(const int* src, int* dest, int size) {
    for(int i = 0; i < size; i++){
        *(dest + i) = *(src + i);
    }
}


// ============================================================
// TODO 5: countOccurrences
// ============================================================
// Count how many times a target value appears in an array.
//
// Examples:
//   int arr[] = {1, 2, 3, 2, 1, 2};
//   countOccurrences(arr, 6, 2) -> 3  (2 appears three times)
//   countOccurrences(arr, 6, 5) -> 0  (5 not found)
//   countOccurrences(arr, 0, 1) -> 0  (empty array)
//
//   int arr2[] = {7, 7, 7};
//   countOccurrences(arr2, 3, 7) -> 3  (all same)
//
// Hint: Simple loop, count matches. Use arr[i] or *(arr + i).
//
// Return type: int
// Parameters: const int* arr, int size, int target
// Write the ENTIRE function below:
int countOccurrences(const int* arr, int size, int target){
    int count = 0;
    for(int i = 0; i < size; i++){
        if(*(arr + i) == target){
            count++;
        }
    }
    return count;
}



// ============================================================
// TODO 6: findMinMax
// ============================================================
// Find the minimum and maximum values in an array.
// Store the results through OUTPUT POINTERS.
//
// Examples:
//   int arr[] = {3, 1, 4, 1, 5, 9};
//   int minVal, maxVal;
//   findMinMax(arr, 6, &minVal, &maxVal);
//   // minVal == 1, maxVal == 9
//
//   int arr2[] = {42};
//   findMinMax(arr2, 1, &minVal, &maxVal);
//   // minVal == 42, maxVal == 42
//
// KEY CONCEPT: Output Parameters via Pointers
//   Sometimes a function needs to return MULTIPLE values.
//   C++ can only return one value, so we use "output parameters":
//   the caller passes POINTERS, and the function writes results
//   through those pointers.
//
//   void getMinMax(int a, int b, int* outMin, int* outMax) {
//       *outMin = (a < b) ? a : b;
//       *outMax = (a > b) ? a : b;
//   }
//
// JAVA COMPARISON:
//   Java would return an object or use a pair class.
//   C++ can write to the caller's variables through pointers.
//
// Hint: Initialize min and max to arr[0].
//       Loop through array, update min/max.
//       Write results: *outMin = min; *outMax = max;
//       Handle size <= 0 by not modifying outMin/outMax.
//
// Return type: void
// Parameters: const int* arr, int size, int* outMin, int* outMax
// Write the ENTIRE function below:
void findMinMax(const int* arr, int size, int* outMin, int* outMax){
    if(size == 0){
        return;
    }
    int min = *arr;
    int max = *arr;
    
    for(int i = 0; i < size; i++){
        if(*(arr+i) < min){
            min = *(arr+i);
        }
        if(*(arr+i) > max){
            max = *(arr+i);
        }
    }
    *outMin = min;
    *outMax = max;
}


// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 7: Pointers & Arrays ===" << std::endl;
    std::cout << std::endl;

    // Test sumArray
    std::cout << "--- sumArray ---" << std::endl;
    int arr1[] = {1, 2, 3, 4, 5};
    std::cout << "sum {1,2,3,4,5}: " << sumArray(arr1, 5) << " (expected: 15)" << std::endl;

    // Test findInArray
    std::cout << "--- findInArray ---" << std::endl;
    int arr2[] = {10, 20, 30, 40, 50};
    const int* found = findInArray(arr2, 5, 30);
    std::cout << "find 30: " << (found ? "found" : "not found") << " (expected: found)" << std::endl;
    const int* notFound = findInArray(arr2, 5, 99);
    std::cout << "find 99: " << (notFound ? "found" : "not found") << " (expected: not found)" << std::endl;

    // Test reverseArray
    std::cout << "--- reverseArray ---" << std::endl;
    int arr3[] = {1, 2, 3, 4, 5};
    reverseArray(arr3, 5);
    std::cout << "reversed: ";
    for (int i = 0; i < 5; i++) std::cout << arr3[i] << " ";
    std::cout << "(expected: 5 4 3 2 1)" << std::endl;

    // Test copyArray
    std::cout << "--- copyArray ---" << std::endl;
    int src[] = {10, 20, 30};
    int dest[3] = {};
    copyArray(src, dest, 3);
    std::cout << "copied: ";
    for (int i = 0; i < 3; i++) std::cout << dest[i] << " ";
    std::cout << "(expected: 10 20 30)" << std::endl;

    // Test countOccurrences
    std::cout << "--- countOccurrences ---" << std::endl;
    int arr4[] = {1, 2, 3, 2, 1, 2};
    std::cout << "count 2 in {1,2,3,2,1,2}: " << countOccurrences(arr4, 6, 2) << " (expected: 3)" << std::endl;

    // Test findMinMax
    std::cout << "--- findMinMax ---" << std::endl;
    int arr5[] = {3, 1, 4, 1, 5, 9};
    int minVal, maxVal;
    findMinMax(arr5, 6, &minVal, &maxVal);
    std::cout << "min: " << minVal << " (expected: 1), max: " << maxVal << " (expected: 9)" << std::endl;

    return 0;
}
#endif
