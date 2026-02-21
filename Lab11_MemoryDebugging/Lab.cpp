#include <iostream>
#include <string>

// ================================================================
// Lab 11: Memory Debugging
// ================================================================
// In C++, YOU manage memory. No garbage collector saves you.
// This lab teaches you to recognize and PREVENT common memory bugs.
//
// THE BIG FOUR MEMORY BUGS:
//
//   1. MEMORY LEAK: Forgetting to delete (memory never freed)
//      int* p = new int(42);
//      p = nullptr;  // LEAK! Lost the only pointer to that memory
//
//   2. USE-AFTER-FREE: Using memory after deleting it
//      int* p = new int(42);
//      delete p;
//      *p = 10;  // CRASH! p points to freed memory
//
//   3. DOUBLE-FREE: Deleting the same memory twice
//      int* p = new int(42);
//      delete p;
//      delete p;  // CRASH! Already freed
//
//   4. BUFFER OVERFLOW: Reading/writing past array bounds
//      int* arr = new int[3];
//      arr[5] = 99;  // CRASH or silent corruption!
//
// THE PATTERN TO PREVENT BUGS:
//   - Always check pointers before using them
//   - Set pointers to nullptr after deleting
//   - Check array bounds before accessing
//   - Track sizes alongside pointers
//
// JAVA COMPARISON:
//   Java prevents ALL of these with garbage collection and
//   ArrayIndexOutOfBoundsException. C++ gives you the power
//   but expects you to be responsible.
// ================================================================

// ============================================================
// TODO 1: safeCopy
// ============================================================
// Safely copy elements from source array to destination array.
// Only copy up to the SMALLER of srcSize and destSize elements.
// Return true if ALL source elements fit in dest, false if truncated.
//
// Examples:
//   int src[] = {1, 2, 3};
//   int dest[5] = {};
//   safeCopy(src, 3, dest, 5)  -> true, dest = {1, 2, 3, 0, 0}
//
//   int dest2[2] = {};
//   safeCopy(src, 3, dest2, 2) -> false, dest2 = {1, 2} (truncated!)
//
//   safeCopy(nullptr, 3, dest, 5) -> false (null source)
//   safeCopy(src, 3, nullptr, 5)  -> false (null dest)
//   safeCopy(src, 0, dest, 5)     -> true  (nothing to copy)
//
// KEY CONCEPT: Buffer Overflow Prevention
//   The #1 security vulnerability in C/C++ is buffer overflow.
//   Functions like C's memcpy and strcpy don't check bounds.
//   ALWAYS check sizes before copying!
//
// JAVA COMPARISON:
//   Java's System.arraycopy() throws ArrayIndexOutOfBoundsException.
//   In C++, writing past the end silently corrupts memory.
//
// Hint: Check for nullptr first. Then figure out how many elements
//       to copy: the smaller of srcSize and destSize.
//       Loop and copy that many. Return whether srcSize <= destSize.
//
// Return type: bool
// Parameters: const int* src, int srcSize, int* dest, int destSize
// Write the ENTIRE function below:
bool safeCopy(const int* src, int srcSize, int* dest, int destSize) {
    // TODO: implement this function
    int loopSize = 0;
    bool retFlag = true;
    if(src == nullptr || dest == nullptr) {
        return false;
    }
    if(srcSize > destSize){ // this would return false;
        loopSize = destSize;
        retFlag = false; 
    } else { 
        loopSize = srcSize;
    }
    for(int i = 0; i < loopSize; i++) {
        *(dest + i) = *(src + i);
    }
    return retFlag;



}

// ============================================================
// TODO 2: safeNew
// ============================================================
// Safely allocate a heap array of the given size.
// Initialize ALL elements to 0.
// If size <= 0, return nullptr (don't allocate).
//
// Examples:
//   int* arr = safeNew(5);
//   // arr points to {0, 0, 0, 0, 0} on the heap
//   // Caller must: delete[] arr;
//
//   int* bad = safeNew(0);   // returns nullptr
//   int* bad2 = safeNew(-3); // returns nullptr
//
// KEY CONCEPT: Defensive Allocation
//   Raw 'new int[size]' has two problems:
//   1. It does NOT zero-initialize (garbage values!)
//   2. 'new int[-1]' is undefined behavior
//   This function handles both.
//
// JAVA COMPARISON:
//   'new int[5]' in Java auto-initializes to 0 and throws
//   NegativeArraySizeException for negatives. C++ does neither!
//
// Hint: Check size first. Use 'new int[size]()' -- the () at the
//       end zero-initializes all elements. Return the pointer.
//
// Return type: int*
// Parameters: int size
// Write the ENTIRE function below:
int* safeNew(int size) {
    // TODO: implement this function
    if(size <= 0) return nullptr;
    int* ret = new int[size]();
    return ret;
}

// ============================================================
// TODO 3: safeDelete
// ============================================================
// Safely delete a heap-allocated single int and set the pointer
// to nullptr. If the pointer is already nullptr, do nothing.
//
// Examples:
//   int* p = new int(42);
//   safeDelete(p);
//   // p is now nullptr, memory is freed
//
//   safeDelete(p);
//   // p is already nullptr, nothing happens (safe!)
//
// KEY CONCEPT: Double-Free Prevention
//   After 'delete ptr', the pointer still holds the OLD address.
//   It's now a "dangling pointer" - pointing to freed memory.
//   If you delete it again: CRASH (double-free).
//
//   The fix: set ptr to nullptr after delete.
//   'delete nullptr' is always safe (does nothing).
//
// WHY int*& (reference to pointer)?
//   We need to modify the CALLER'S pointer (set it to nullptr).
//   If we took int* by value, we'd only null out our local copy.
//   This is exactly like Lab 9's reference parameters!
//
// Hint: delete ptr; ptr = nullptr; -- that's the whole pattern.
//       The nullptr check is optional since delete nullptr is safe.
//
// Return type: void
// Parameter: int*& ptr
// Write the ENTIRE function below:
void safeDelete(int*& ptr) {
    if(ptr == nullptr) return;
    delete ptr;
    ptr = nullptr;
}

// ============================================================
// TODO 4: safeDeleteArray
// ============================================================
// Safely delete a heap-allocated array AND reset the size to 0.
// Sets the pointer to nullptr after deletion.
//
// Examples:
//   int* arr = new int[5]{1, 2, 3, 4, 5};
//   int size = 5;
//   safeDeleteArray(arr, size);
//   // arr is now nullptr, size is now 0
//
//   safeDeleteArray(arr, size);
//   // Already null, nothing happens (safe!)
//
// KEY CONCEPT: Complete Cleanup Pattern
//   When managing dynamic arrays, you track BOTH a pointer AND a size.
//   Cleaning up means resetting BOTH. This is exactly what std::vector
//   does in its destructor -- it's the RAII pattern you'll learn soon.
//
// Hint: delete[] arr; arr = nullptr; size = 0;
//       Both parameters are references so the caller's variables update.
//
// Return type: void
// Parameters: int*& arr, int& size
// Write the ENTIRE function below:
void safeDeleteArray(int*& arr, int& size) {
    delete[] arr; 
    arr = nullptr;
    size = 0;
    return;
}
// ============================================================
// TODO 5: safeResize
// ============================================================
// Resize a dynamic array safely:
//   1. Allocate a new array of newSize (zero-initialized)
//   2. Copy elements from old array (up to smaller of oldSize/newSize)
//   3. Delete the old array (if not nullptr)
//   4. Return the new array
//
// If newSize <= 0, delete old and return nullptr.
//
// Examples:
//   int* arr = new int[3]{10, 20, 30};
//   arr = safeResize(arr, 3, 5);
//   // arr is now {10, 20, 30, 0, 0} -- grew, new elements are 0
//
//   arr = safeResize(arr, 5, 2);
//   // arr is now {10, 20} -- shrank, extra elements lost
//
//   arr = safeResize(arr, 2, 0);
//   // arr is now nullptr -- size 0 means no array
//
//   arr = safeResize(nullptr, 0, 3);
//   // arr is now {0, 0, 0} -- created from nothing
//
// KEY CONCEPT: This is what std::vector does internally
//   When a vector runs out of capacity, it:
//   1. Allocates a bigger array
//   2. Copies all elements
//   3. Deletes the old array
//   4. Updates its internal pointer
//   You're doing exactly that!
//
// Hint: Handle newSize <= 0 first (delete old, return nullptr).
//       Allocate new array with safeNew (or new int[newSize]()).
//       Copy min(oldSize, newSize) elements.
//       Delete old with delete[] (check for nullptr first).
//       Return new array.
//
// Return type: int*
// Parameters: int* old, int oldSize, int newSize
// Write the ENTIRE function below:
int* safeResize(int* old, int oldSize, int newSize) {
    if(newSize <= 0){
        delete[] old;
        return nullptr;
    }
    int* newArr = new int[newSize]();
    int loops = 0;
    if(newSize < oldSize){
        loops = newSize;
    } else {
        loops = oldSize;
    }
    for(int i = 0; i < loops; i++) {
        *(newArr + i) = *(old + i);
    }
    delete[] old;
    old = nullptr;
    return newArr;
}

// ============================================================
// TODO 6: diagnosePointer
// ============================================================
// Given a pointer, an array's start address, and the array size,
// determine if the pointer is:
//   - "null"          (ptr is nullptr)
//   - "valid"         (ptr points within the array bounds)
//   - "out of bounds" (non-null but outside the array)
//
// Examples:
//   int arr[5] = {10, 20, 30, 40, 50};
//   diagnosePointer(nullptr, arr, 5)    -> "null"
//   diagnosePointer(&arr[0], arr, 5)    -> "valid"   (first element)
//   diagnosePointer(&arr[4], arr, 5)    -> "valid"   (last element)
//   diagnosePointer(&arr[2], arr, 5)    -> "valid"   (middle)
//   diagnosePointer(arr + 5, arr, 5)    -> "out of bounds" (one past end)
//   diagnosePointer(arr - 1, arr, 5)    -> "out of bounds" (before start)
//
// KEY CONCEPT: Pointer Bounds Checking
//   A pointer is "valid" for an array if:
//     ptr >= arrayStart AND ptr < arrayStart + arraySize
//   This is how bounds-checking containers work internally!
//
// JAVA COMPARISON:
//   Java checks bounds automatically and throws
//   ArrayIndexOutOfBoundsException. In C++, you must check yourself.
//
// Hint: Check nullptr first. Then check if ptr >= arrayStart
//       AND ptr < (arrayStart + arraySize). If both true, "valid".
//       Otherwise "out of bounds".
//       If arraySize <= 0, any non-null pointer is "out of bounds".
//
// Return type: std::string
// Parameters: const int* ptr, const int* arrayStart, int arraySize
// Write the ENTIRE function below:
std::string diagnosePointer(const int* ptr, const int* arrayStart, int arraySize) {
    if(ptr == nullptr) return "null"; 
    if(arraySize <= 0) return "out of bounds";
    if(ptr >= arrayStart && ptr < (arrayStart + arraySize)){
        return "valid";
    }
    return "out of bounds";
}

// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 11: Memory Debugging ===" << std::endl;
    std::cout << std::endl;

    // Test safeCopy
    std::cout << "--- safeCopy ---" << std::endl;
    int src[] = {1, 2, 3};
    int dest[5] = {};
    bool fit = safeCopy(src, 3, dest, 5);
    std::cout << "safeCopy({1,2,3}, dest[5]): fit=" << (fit ? "true" : "false");
    std::cout << " dest={" << dest[0] << "," << dest[1] << "," << dest[2] << "}" << std::endl;

    // Test safeNew
    std::cout << "--- safeNew ---" << std::endl;
    int* arr = safeNew(3);
    if (arr) {
        std::cout << "safeNew(3): {" << arr[0] << "," << arr[1] << "," << arr[2] << "} (expected: all 0)" << std::endl;
        delete[] arr;
    }
    int* bad = safeNew(-1);
    std::cout << "safeNew(-1): " << (bad == nullptr ? "nullptr" : "ERROR") << " (expected: nullptr)" << std::endl;

    // Test safeDelete
    std::cout << "--- safeDelete ---" << std::endl;
    int* p = new int(42);
    safeDelete(p);
    std::cout << "After safeDelete: " << (p == nullptr ? "nullptr" : "ERROR") << " (expected: nullptr)" << std::endl;

    // Test safeDeleteArray
    std::cout << "--- safeDeleteArray ---" << std::endl;
    int* darr = new int[3]{1, 2, 3};
    int dsize = 3;
    safeDeleteArray(darr, dsize);
    std::cout << "After safeDeleteArray: ptr=" << (darr == nullptr ? "nullptr" : "ERROR")
              << " size=" << dsize << " (expected: nullptr, 0)" << std::endl;

    // Test safeResize
    std::cout << "--- safeResize ---" << std::endl;
    int* rarr = new int[3]{10, 20, 30};
    rarr = safeResize(rarr, 3, 5);
    if (rarr) {
        std::cout << "safeResize(3->5): {" << rarr[0] << "," << rarr[1] << ","
                  << rarr[2] << "," << rarr[3] << "," << rarr[4] << "}" << std::endl;
        delete[] rarr;
    }

    // Test diagnosePointer
    std::cout << "--- diagnosePointer ---" << std::endl;
    int darr2[5] = {10, 20, 30, 40, 50};
    std::cout << "nullptr: " << diagnosePointer(nullptr, darr2, 5) << " (expected: null)" << std::endl;
    std::cout << "&arr[0]: " << diagnosePointer(&darr2[0], darr2, 5) << " (expected: valid)" << std::endl;
    std::cout << "arr+5:   " << diagnosePointer(darr2 + 5, darr2, 5) << " (expected: out of bounds)" << std::endl;

    return 0;
}
#endif
