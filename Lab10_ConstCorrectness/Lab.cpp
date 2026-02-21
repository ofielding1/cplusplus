#include <iostream>
#include <string>
#include <vector>

// ================================================================
// Lab 10: Const Correctness
// ================================================================
// "const" means "I promise not to modify this."
// The compiler ENFORCES this promise - if you break it, code won't compile.
//
// WHY CONST?
//   1. Prevents accidental modification (bugs caught at compile time!)
//   2. Documents intent (reader knows what's read-only)
//   3. Enables optimization (compiler can make assumptions)
//   4. Required for temporary values (string literals, rvalues)
//
// KEY SYNTAX:
//   const int x = 42;              // Constant variable (can't change x)
//   const int* ptr = &x;           // Pointer to const (can't change *ptr)
//   int* const ptr = &x;           // Const pointer (can't change ptr itself)
//   const int* const ptr = &x;     // Both const
//
// THE GOLDEN RULE FOR PARAMETERS:
//   If you don't modify it, make it const!
//   void print(const std::string& text);     // Read-only access
//   void modify(std::string& text);          // Will modify
//
// JAVA COMPARISON:
//   Java's "final" is similar but weaker:
//     final int x = 42;            // Like const int x = 42;
//     final String s = "hello";    // Can't reassign, but...
//     // Java has no const parameters or const pointers
//   C++ const is much more powerful and precise.
// ================================================================

// ============================================================
// TODO 1: sumVector
// ============================================================
// Calculate the sum of all elements in a vector.
// The vector is passed by CONST reference - you cannot modify it.
//
// Examples:
//   sumVector({1, 2, 3, 4, 5})  -> 15
//   sumVector({10})             -> 10
//   sumVector({})               -> 0
//   sumVector({-1, -2, -3})     -> -6
//
// KEY CONCEPT: const std::vector<int>&
//   The "const" means this function promises NOT to modify the vector.
//   You can READ elements: vec[i], vec.at(i), vec.size()
//   You CANNOT modify: vec.push_back(), vec[i] = x, vec.clear()
//
//   If you accidentally try to modify it, the COMPILER stops you:
//     void bad(const std::vector<int>& v) {
//         v.push_back(1);  // ERROR! v is const!
//         v[0] = 99;       // ERROR! v is const!
//     }
//
// WHY CONST REF?
//   - const: we don't need to modify the vector
//   - &: avoid copying (a vector with 1 million elements would be slow to copy)
//   - Together: efficient AND safe
//
// Hint: Simple loop to sum all elements. Use range-based for or index loop.
//
// Return type: int
// Parameter: const std::vector<int>& vec
// Write the ENTIRE function below:
int sumVector(const std::vector<int>& vec) {
    int sum = 0;
    for(int num : vec) { 
        sum+=num;
    }
    return sum;
}


// ============================================================
// TODO 2: findElement
// ============================================================
// Search for a target value in an array.
// Return a POINTER-TO-CONST for the first match, or nullptr if not found.
//
// Examples:
//   int arr[] = {10, 20, 30, 40};
//   const int* result = findElement(arr, 4, 30);
//   // *result == 30
//   // *result = 99;  // ERROR! result is pointer to CONST
//
//   findElement(arr, 4, 99)  -> nullptr (not found)
//   findElement(arr, 0, 10)  -> nullptr (empty)
//
// KEY CONCEPT: const int*
//   "const int*" means "pointer to a constant int".
//   You can READ the value:   *result  (OK)
//   You CANNOT write through: *result = 99  (ERROR!)
//
//   This is like saying: "Here's where the data is, but don't change it."
//
//   Reading the pointer: Read the const diagram right-to-left:
//     const int* ptr;    -> ptr is a pointer to (int that is const)
//     int* const ptr;    -> ptr is a (const pointer) to int
//     const int* const;  -> ptr is a (const pointer) to (const int)
//
// Hint: This is very similar to Lab 7's findInArray, but now the
//       return type is const int* to prevent modification.
//
// Return type: const int*
// Parameters: const int* arr, int size, int target
// Write the ENTIRE function below:
const int* findElement(const int* arr, int size, int target) {
    for(int i = 0; i < size; i++){
        if(*(arr + i) == target){
            return arr + i;
        }
    }
    return nullptr;
}


// ============================================================
// TODO 3: countMatches
// ============================================================
// Count how many elements in the vector equal the target.
//
// Examples:
//   countMatches({1, 2, 3, 2, 1}, 2)  -> 2
//   countMatches({5, 5, 5}, 5)        -> 3
//   countMatches({1, 2, 3}, 4)        -> 0
//   countMatches({}, 1)               -> 0
//
// KEY CONCEPT:
//   Notice the parameter is const std::vector<int>&.
//   This function only READS the vector, never modifies it.
//   Using const documents this promise to anyone reading the code.
//
// Hint: Simple counting loop. Can use range-based for.
//
// Return type: int
// Parameters: const std::vector<int>& vec, int target
// Write the ENTIRE function below:
int countMatches(const std::vector<int>& vec, int target) {
    int count = 0;
    for(int num : vec) {
        if(num == target) {
            count++;
        }
    }
    return count;
}

// ============================================================
// TODO 4: maxElement
// ============================================================
// Return a pointer-to-const to the largest element in an array.
// If the array is empty (size <= 0), return nullptr.
//
// Examples:
//   int arr[] = {3, 1, 4, 1, 5, 9};
//   const int* max = maxElement(arr, 6);
//   // *max == 9
//   // max points to arr[5]
//
//   maxElement(arr, 0)  -> nullptr (empty)
//
// KEY CONCEPT:
//   Returning const int* means the caller can SEE the max but
//   cannot CHANGE it through this pointer. This protects the array
//   from accidental modification.
//
// Hint: Track pointer to current max. Loop and update.
//       Return the pointer, not the value.
//
// Return type: const int*
// Parameters: const int* arr, int size
// Write the ENTIRE function below:
const int* maxElement(const int* arr, int size) {
    if(size == 0) return nullptr;
    const int* max = arr;
    for(int i = 0; i < size; i++) {
        if(*(max) < *(arr + i)){
            max = arr + i;
        }
    }
    return max;

}


// ============================================================
// TODO 5: compareArrays
// ============================================================
// Check if two arrays have identical contents.
// Both arrays have the same size.
//
// Examples:
//   int a[] = {1, 2, 3}, b[] = {1, 2, 3};
//   compareArrays(a, b, 3)  -> true
//
//   int c[] = {1, 2, 3}, d[] = {1, 2, 4};
//   compareArrays(c, d, 3)  -> false
//
//   compareArrays(a, b, 0)  -> true (empty arrays are equal)
//
//   int e[] = {1}, f[] = {1};
//   compareArrays(e, f, 1)  -> true
//
// KEY CONCEPT:
//   Both arrays are const int* - we only READ, never modify.
//   Remember Lab 4a: you can't compare arrays with == in C++!
//   arr1 == arr2 compares ADDRESSES, not contents.
//   You MUST loop through element by element.
//
// Hint: Loop through both arrays, compare element by element.
//       If any differ, return false. If loop completes, return true.
//
// Return type: bool
// Parameters: const int* a, const int* b, int size
// Write the ENTIRE function below:
bool compareArrays(const int* a, const int* b, int size) {
    if(size == 0) return true;
    for(int i = 0; i < size; i++) { 
        if(*(a + i) != *(b + i)){
            return false;
        }
    }
    return true;
}


// ============================================================
// TODO 6: vectorToString
// ============================================================
// Format a vector as a string like "{1, 2, 3}".
// Empty vector returns "{}".
//
// Examples:
//   vectorToString({1, 2, 3})     -> "{1, 2, 3}"
//   vectorToString({42})          -> "{42}"
//   vectorToString({})            -> "{}"
//   vectorToString({-1, 0, 1})    -> "{-1, 0, 1}"
//
// KEY CONCEPT:
//   The vector is const - we only read it to build the string.
//   This is a very common pattern: take const input, produce new output.
//
// RECALL from Lab 4a:
//   The trailing delimiter problem applies here too!
//   Don't put ", " after the last element.
//
// Hint: Start with "{". Add each element with std::to_string().
//       Add ", " between elements (not after the last one).
//       End with "}".
//
// Return type: std::string
// Parameter: const std::vector<int>& vec
// Write the ENTIRE function below:
std::string vectorToString(const std::vector<int>& vec){
    if(vec.size() == 0) return "{}";
    std::string retStr;
    retStr.push_back('{');
    for(int num : vec){
        retStr += std::to_string(num);
        retStr += ", ";
    }
    retStr.pop_back();
    retStr.pop_back();
    retStr.push_back('}');
    return retStr;
}


// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 10: Const Correctness ===" << std::endl;
    std::cout << std::endl;

    // Test sumVector
    std::cout << "--- sumVector ---" << std::endl;
    std::cout << "sum {1,2,3,4,5}: " << sumVector({1, 2, 3, 4, 5}) << " (expected: 15)" << std::endl;

    // Test findElement
    std::cout << "--- findElement ---" << std::endl;
    int arr[] = {10, 20, 30, 40};
    const int* found = findElement(arr, 4, 30);
    std::cout << "find 30: " << (found ? std::to_string(*found) : "nullptr") << " (expected: 30)" << std::endl;

    // Test countMatches
    std::cout << "--- countMatches ---" << std::endl;
    std::cout << "count 2 in {1,2,3,2,1}: " << countMatches({1, 2, 3, 2, 1}, 2) << " (expected: 2)" << std::endl;

    // Test maxElement
    std::cout << "--- maxElement ---" << std::endl;
    int arr2[] = {3, 1, 4, 1, 5, 9};
    const int* max = maxElement(arr2, 6);
    std::cout << "max {3,1,4,1,5,9}: " << (max ? std::to_string(*max) : "nullptr") << " (expected: 9)" << std::endl;

    // Test compareArrays
    std::cout << "--- compareArrays ---" << std::endl;
    int a[] = {1, 2, 3}, b[] = {1, 2, 3}, c[] = {1, 2, 4};
    std::cout << "{1,2,3} == {1,2,3}: " << (compareArrays(a, b, 3) ? "true" : "false") << " (expected: true)" << std::endl;
    std::cout << "{1,2,3} == {1,2,4}: " << (compareArrays(a, c, 3) ? "true" : "false") << " (expected: false)" << std::endl;

    // Test vectorToString
    std::cout << "--- vectorToString ---" << std::endl;
    std::cout << "vectorToString({1,2,3}): " << vectorToString({1, 2, 3}) << " (expected: {1, 2, 3})" << std::endl;
    std::cout << "vectorToString({}): " << vectorToString({}) << " (expected: {})" << std::endl;

    return 0;
}
#endif
