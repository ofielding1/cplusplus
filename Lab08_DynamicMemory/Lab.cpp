#include <iostream>
#include <string>

// ================================================================
// Lab 8: Dynamic Memory (new / delete)
// ================================================================
// So far, all variables have been on the STACK (automatic memory).
// Now we learn to allocate memory on the HEAP (dynamic memory).
//
// STACK vs HEAP:
//   Stack: Fast, automatic, limited size, destroyed when scope ends
//   Heap:  Slower, manual, large, persists until YOU delete it
//
// KEY SYNTAX:
//   int* ptr = new int(42);     // Allocate ONE int on heap, value 42
//   delete ptr;                  // Free it when done
//
//   int* arr = new int[5];      // Allocate ARRAY of 5 ints on heap
//   delete[] arr;                // Free array (note the []!)
//
// THE #1 RULE:
//   Every "new" MUST have a matching "delete".
//   Every "new[]" MUST have a matching "delete[]".
//   Forget delete = MEMORY LEAK (memory wasted forever).
//   Use delete on new[] = UNDEFINED BEHAVIOR (crash/corruption).
//
// JAVA COMPARISON:
//   Java:  int[] arr = new int[5];  // Garbage collector frees it
//   C++:   int* arr = new int[5];   // YOU must delete[] arr!
//
// WHY HEAP?
//   1. Data that outlives the function that created it
//   2. Size not known at compile time (dynamic sizing)
//   3. Large data that won't fit on the stack
// ================================================================

// ============================================================
// TODO 1: createInt
// ============================================================
// Allocate a single int on the heap with the given value.
// Return a pointer to it.
//
// Examples:
//   int* p = createInt(42);
//   // *p == 42
//   // Caller is responsible for: delete p;
//
//   int* q = createInt(0);
//   // *q == 0
//
// KEY CONCEPT:
//   new int(value)  allocates one int and initializes it.
//   Returns a pointer to the allocated memory.
//
// Hint: One line: return new int(value);
//       But understand what this does:
//       1. Finds space on the heap
//       2. Creates an int there
//       3. Sets it to value
//       4. Returns the address
//
// Return type: int*
// Parameter: int value
// Write the ENTIRE function below:
int* createInt(int value){
    return new int(value);
}


// ============================================================
// TODO 2: createArray
// ============================================================
// Allocate an array of ints on the heap, fill with fillValue.
// Return a pointer to the first element.
//
// Examples:
//   int* arr = createArray(3, 0);
//   // arr[0] == 0, arr[1] == 0, arr[2] == 0
//   // Caller must: delete[] arr;
//
//   int* arr2 = createArray(5, 7);
//   // All five elements are 7
//
//   int* arr3 = createArray(0, 5);
//   // Edge case: size 0, return new int[0] (valid but empty)
//
// KEY CONCEPT:
//   new int[size]  allocates an array of 'size' ints.
//   Unlike stack arrays, size can be a VARIABLE (not just a constant).
//   The elements are NOT initialized - you must fill them yourself!
//
// DANGER:
//   Must use delete[] (not delete) to free arrays!
//   delete   = free single object
//   delete[] = free array of objects
//
// Hint: Allocate with new int[size], then loop to fill each element.
//
// Return type: int*
// Parameters: int size, int fillValue
// Write the ENTIRE function below:
int* createArray(int size, int fillValue) {
    int* arr = new int[size];
    for(int i = 0; i < size; i++){
        *(arr+i) = fillValue;
    }
    return arr;

}



// TODO 3: duplicateArray
// ============================================================
// Create a copy of an array on the heap.
// Allocate new memory and copy all elements from source.
//
// Examples:
//   int original[] = {1, 2, 3};
//   int* copy = duplicateArray(original, 3);
//   // copy[0]==1, copy[1]==2, copy[2]==3
//   // copy is a SEPARATE copy - modifying copy doesn't affect original
//   // Caller must: delete[] copy;
//
//   int* empty = duplicateArray(original, 0);
//   // Edge case: empty array
//
// KEY CONCEPT:
//   This is how you make a "deep copy" in C++.
//   Just copying the pointer would give you two pointers to the SAME data.
//   To get independent copies, you must allocate new memory and copy values.
//
// JAVA COMPARISON:
//   Java: int[] copy = original.clone();  // Easy!
//   C++:  Allocate new memory, loop and copy each element
//
// Hint: 1. Allocate new array: int* copy = new int[size];
//       2. Loop: copy[i] = src[i];
//       3. Return copy;
//
// Return type: int*
// Parameters: const int* src, int size
// Write the ENTIRE function below:
int* duplicateArray(const int* src, int size) {
    int* copy = new int[size];
    for(int i = 0; i < size; i++) {
        copy[i] = src[i];
    }
    return copy;
}


// ============================================================
// TODO 4: createRange
// ============================================================
// Allocate a heap array containing sequential numbers.
// Starting from 'start', create 'count' numbers.
//
// Examples:
//   int* r = createRange(1, 5);
//   // r[0]==1, r[1]==2, r[2]==3, r[3]==4, r[4]==5
//   // Caller must: delete[] r;
//
//   int* r2 = createRange(10, 3);
//   // r2[0]==10, r2[1]==11, r2[2]==12
//
//   int* r3 = createRange(-2, 4);
//   // r3[0]==-2, r3[1]==-1, r3[2]==0, r3[3]==1
//
//   int* r4 = createRange(5, 0);
//   // Edge case: count 0, return empty array
//
// Hint: Allocate new int[count], fill with start, start+1, start+2, ...
//
// Return type: int*
// Parameters: int start, int count
// Write the ENTIRE function below:
int* createRange(int start, int count) {
    int* retArr = new int[count];
    if(count == 0){
        return retArr;
    }
    for(int i = 0; i < count; i++){
        retArr[i] = start + i;
    }
    return retArr;
}


// ============================================================
// TODO 5: resizeArray
// ============================================================
// Create a new array with a different size, copying existing data.
// If newSize > oldSize, extra elements should be filled with 0.
// If newSize < oldSize, only the first newSize elements are copied.
// Return the new array. The CALLER is responsible for deleting
// both the old and new arrays.
//
// Examples:
//   int* arr = new int[3]{1, 2, 3};
//
//   int* bigger = resizeArray(arr, 3, 5);
//   // bigger[0]==1, bigger[1]==2, bigger[2]==3, bigger[3]==0, bigger[4]==0
//   // Caller must: delete[] arr; delete[] bigger;
//
//   int* smaller = resizeArray(arr, 3, 2);
//   // smaller[0]==1, smaller[1]==2
//   // (element 3 was dropped)
//
//   int* same = resizeArray(arr, 3, 3);
//   // same[0]==1, same[1]==2, same[2]==3
//
// KEY CONCEPT:
//   C++ arrays have FIXED size after creation.
//   To "resize", you must:
//   1. Allocate a new array with the desired size
//   2. Copy elements from old to new
//   3. The caller deletes the old array when ready
//
//   This is basically what std::vector does internally when it grows!
//
// Hint: Allocate new int[newSize].
//       Copy min(oldSize, newSize) elements.
//       If newSize > oldSize, fill remaining with 0.
//       Return the new array.
//
// Return type: int*
// Parameters: const int* old, int oldSize, int newSize
// Write the ENTIRE function below:
int* resizeArray(const int* old, int oldSize, int newSize) {
    int* newArr = new int[newSize];
    for(int i = 0; i < newSize;i++){
        if(i >= oldSize){
            newArr[i] = 0;
        } else{
            newArr[i] = old[i];
        }

    }
    return newArr;

}


// ============================================================
// TODO 6: mergeArrays
// ============================================================
// Merge two arrays into a single new heap-allocated array.
// Array 'a' elements come first, then array 'b' elements.
//
// Examples:
//   int a[] = {1, 2, 3};
//   int b[] = {4, 5};
//   int* merged = mergeArrays(a, 3, b, 2);
//   // merged[0]==1, merged[1]==2, merged[2]==3, merged[3]==4, merged[4]==5
//   // Caller must: delete[] merged;
//
//   int* m2 = mergeArrays(a, 3, b, 0);
//   // m2[0]==1, m2[1]==2, m2[2]==3 (only a's elements)
//
//   int* m3 = mergeArrays(a, 0, b, 2);
//   // m3[0]==4, m3[1]==5 (only b's elements)
//
//   int* m4 = mergeArrays(a, 0, b, 0);
//   // Empty array (size 0)
//
// Hint: Total size = sizeA + sizeB.
//       Allocate new array, copy a's elements, then b's elements.
//       Watch your indices: b's elements start at index sizeA.
//
// Return type: int*
// Parameters: const int* a, int sizeA, const int* b, int sizeB
// Write the ENTIRE function below:
int* mergeArrays(const int* a, int sizeA, const int* b, int sizeB) {
    int totalSize = sizeA + sizeB;
    int* retArr = new int[totalSize];
    for(int i = 0; i < sizeA; i++){
        retArr[i] = a[i];
    }
    for(int i = 0; i < sizeB; i++) {
        retArr[i + sizeA] = b[i];
    }
    return retArr;

}


// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 8: Dynamic Memory ===" << std::endl;
    std::cout << std::endl;

    // Test createInt
    std::cout << "--- createInt ---" << std::endl;
    int* p1 = createInt(42);
    std::cout << "createInt(42): " << *p1 << " (expected: 42)" << std::endl;
    delete p1;

    // Test createArray
    std::cout << "--- createArray ---" << std::endl;
    int* arr1 = createArray(3, 7);
    std::cout << "createArray(3, 7): ";
    for (int i = 0; i < 3; i++) std::cout << arr1[i] << " ";
    std::cout << "(expected: 7 7 7)" << std::endl;
    delete[] arr1;

    // Test duplicateArray
    std::cout << "--- duplicateArray ---" << std::endl;
    int original[] = {10, 20, 30};
    int* copy = duplicateArray(original, 3);
    std::cout << "duplicateArray: ";
    for (int i = 0; i < 3; i++) std::cout << copy[i] << " ";
    std::cout << "(expected: 10 20 30)" << std::endl;
    delete[] copy;

    // Test createRange
    std::cout << "--- createRange ---" << std::endl;
    int* range = createRange(1, 5);
    std::cout << "createRange(1, 5): ";
    for (int i = 0; i < 5; i++) std::cout << range[i] << " ";
    std::cout << "(expected: 1 2 3 4 5)" << std::endl;
    delete[] range;

    // Test resizeArray
    std::cout << "--- resizeArray ---" << std::endl;
    int* small = new int[3]{1, 2, 3};
    int* bigger = resizeArray(small, 3, 5);
    std::cout << "resizeArray(3->5): ";
    for (int i = 0; i < 5; i++) std::cout << bigger[i] << " ";
    std::cout << "(expected: 1 2 3 0 0)" << std::endl;
    delete[] small;
    delete[] bigger;

    // Test mergeArrays
    std::cout << "--- mergeArrays ---" << std::endl;
    int a[] = {1, 2, 3};
    int b[] = {4, 5};
    int* merged = mergeArrays(a, 3, b, 2);
    std::cout << "mergeArrays: ";
    for (int i = 0; i < 5; i++) std::cout << merged[i] << " ";
    std::cout << "(expected: 1 2 3 4 5)" << std::endl;
    delete[] merged;

    return 0;
}
#endif
