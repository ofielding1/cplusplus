#include <iostream>
#include <string>
#include <memory>

// ================================================================
// Lab 12: Smart Pointers
// ================================================================
// Smart pointers are C++'s answer to Java's garbage collector.
// They automatically delete memory when it's no longer needed.
//
// TWO MAIN TYPES:
//
//   std::unique_ptr<T> - EXCLUSIVE ownership (one owner)
//     - Only ONE unique_ptr can own the memory at a time
//     - Cannot be copied (would create two owners!)
//     - CAN be moved (transfers ownership)
//     - Memory freed when the unique_ptr is destroyed
//
//   std::shared_ptr<T> - SHARED ownership (multiple owners)
//     - Multiple shared_ptrs can own the same memory
//     - Uses a reference count (tracks how many owners)
//     - Memory freed when the LAST owner is destroyed
//     - More overhead than unique_ptr (atomic ref counting)
//
// CREATING SMART POINTERS:
//   auto p1 = std::make_unique<int>(42);      // unique_ptr to int(42)
//   auto p2 = std::make_shared<int>(42);      // shared_ptr to int(42)
//   auto arr = std::make_unique<int[]>(5);    // unique_ptr to int[5]
//
// USING THEM:
//   *p1 = 10;              // Dereference, just like raw pointers
//   p1.get();              // Get the raw pointer (don't delete it!)
//   p1 == nullptr;         // Check if empty
//   std::move(p1);         // Transfer ownership (p1 becomes nullptr)
//   p2.use_count();        // How many shared owners?
//
// JAVA COMPARISON:
//   Java references ≈ shared_ptr (GC frees when no refs remain)
//   unique_ptr has no Java equivalent (exclusive ownership)
//
// WHY THIS MATTERS:
//   Modern C++ rarely uses raw new/delete. Smart pointers give you
//   automatic memory management WITHOUT a garbage collector.
//   Rule: If you're typing 'new', think "should I use make_unique?"
// ================================================================

// ============================================================
// TODO 1: makeUnique
// ============================================================
// Create a unique_ptr<int> holding the given value and return it.
// This replaces the 'createInt' pattern from Lab 8.
//
// Examples:
//   auto p = makeUnique(42);
//   // *p == 42
//   // p is a unique_ptr<int> - memory auto-freed when p goes out of scope!
//
//   auto p2 = makeUnique(0);
//   // *p2 == 0
//
//   auto p3 = makeUnique(-5);
//   // *p3 == -5
//
// KEY CONCEPT: std::make_unique
//   Instead of:  int* p = new int(42);     // Must remember to delete!
//   Write:       auto p = make_unique<int>(42);  // Auto-deletes!
//
//   make_unique<T>(args...) creates a unique_ptr<T> initialized
//   with the given arguments. No 'new' needed!
//
// JAVA COMPARISON:
//   Integer obj = new Integer(42);  // Java - GC cleans up
//   auto p = make_unique<int>(42);  // C++ - unique_ptr cleans up
//
// Hint: One line: return std::make_unique<int>(value);
//
// Return type: std::unique_ptr<int>
// Parameter: int value
// Write the ENTIRE function below:
std::unique_ptr<int> makeUnique(int value) {
    return std::make_unique<int>(value);
}

// ============================================================
// TODO 2: makeUniqueArray
// ============================================================
// Create a unique_ptr<int[]> holding a dynamic array of the given
// size, with ALL elements set to fillValue.
// If size <= 0, return an empty unique_ptr (nullptr).
//
// Examples:
//   auto arr = makeUniqueArray(3, 7);
//   // arr[0]==7, arr[1]==7, arr[2]==7
//   // Memory auto-freed when arr goes out of scope!
//
//   auto arr2 = makeUniqueArray(1, 42);
//   // arr2[0] == 42
//
//   auto empty = makeUniqueArray(0, 5);
//   // empty == nullptr
//
// KEY CONCEPT: unique_ptr<int[]>
//   Note the [] in the type! This tells unique_ptr to use delete[]
//   instead of delete. Without [], you'd get undefined behavior
//   when freeing an array.
//
//   unique_ptr<int>    -> calls delete   (single object)
//   unique_ptr<int[]>  -> calls delete[] (array)
//
// Hint: Check size first. Create with make_unique<int[]>(size)
//       which zero-initializes. Then loop to set each element
//       to fillValue. Return the unique_ptr.
//
// Return type: std::unique_ptr<int[]>
// Parameters: int size, int fillValue
// Write the ENTIRE function below:
std::unique_ptr<int[]> makeUniqueArray(int size, int fillValue) {
    if(size <= 0){
        return nullptr;
    }
    auto retArr = std::make_unique<int[]>(size);
    for(int i = 0; i < size; i++){
        retArr[i] = fillValue;
    }
    return retArr;
}

// ============================================================
// TODO 3: transferOwnership
// ============================================================
// Transfer ownership of a unique_ptr from source to the return value.
// After this call, source should be nullptr (it no longer owns anything).
//
// Examples:
//   auto original = std::make_unique<int>(42);
//   auto transferred = transferOwnership(original);
//   // *transferred == 42
//   // original == nullptr (ownership moved!)
//
//   std::unique_ptr<int> empty;
//   auto result = transferOwnership(empty);
//   // result == nullptr (nothing to transfer)
//
// KEY CONCEPT: std::move
//   unique_ptr CANNOT be copied (that would create two owners!).
//   To transfer ownership, you must use std::move():
//
//   std::unique_ptr<int> a = std::make_unique<int>(42);
//   std::unique_ptr<int> b = a;              // ERROR! Can't copy!
//   std::unique_ptr<int> b = std::move(a);   // OK! a is now nullptr
//
//   std::move() says: "I'm done with this, take my resources."
//
// JAVA COMPARISON:
//   Java references can be freely copied (shared ownership).
//   C++ unique_ptr forces you to be explicit: "Who owns this?"
//   This prevents the "who deletes this?" confusion.
//
// Hint: return std::move(source);
//       This moves the internal pointer from source to the return value.
//
// Return type: std::unique_ptr<int>
// Parameter: std::unique_ptr<int>& source
// Write the ENTIRE function below:
std::unique_ptr<int> transferOwnership(std::unique_ptr<int>& source) {
    return std::move(source);
}

// ============================================================
// TODO 4: makeShared
// ============================================================
// Create a shared_ptr<int> holding the given value and return it.
//
// Examples:
//   auto p = makeShared(42);
//   // *p == 42
//   // p.use_count() == 1 (one owner)
//
//   auto p2 = p;  // Copy is OK! (unlike unique_ptr)
//   // p.use_count() == 2 (two owners now)
//   // p2.use_count() == 2 (same count - they share!)
//
// KEY CONCEPT: Reference Counting
//   shared_ptr keeps a COUNT of how many shared_ptrs point to
//   the same memory. When a copy is made, count goes up.
//   When a shared_ptr is destroyed, count goes down.
//   When count reaches 0, memory is freed.
//
//   This is basically how Java's garbage collector works
//   (simplified), but without the stop-the-world pauses!
//
// Hint: return std::make_shared<int>(value);
//
// Return type: std::shared_ptr<int>
// Parameter: int value
// Write the ENTIRE function below:
std::shared_ptr<int> makeShared(int value) {
    return std::make_shared<int>(value);
}

// ============================================================
// TODO 5: countOwners
// ============================================================
// Return the number of owners (reference count) of a shared_ptr.
//
// IMPORTANT: This function takes the shared_ptr BY VALUE.
// That means the parameter is a COPY, which adds +1 to the count!
//
// Examples:
//   auto p = std::make_shared<int>(42);
//   // p.use_count() outside == 1
//   countOwners(p)  -> 2  (p + the parameter copy)
//
//   auto p2 = p;  // Now 2 owners
//   countOwners(p) -> 3  (p + p2 + the parameter copy)
//
// KEY CONCEPT: Passing shared_ptr by Value
//   When you pass a shared_ptr by value, a copy is made.
//   This increments the reference count (involves an atomic operation).
//   That's why shared_ptr parameters should usually be:
//     const std::shared_ptr<int>&  (by const reference, no copy)
//   Unless you intentionally want to take shared ownership.
//
// Hint: Just return ptr.use_count();
//       The interesting part is understanding WHY the count is
//       one more than expected (because the parameter is a copy).
//
// Return type: int
// Parameter: std::shared_ptr<int> ptr  (BY VALUE - intentional!)
// Write the ENTIRE function below:
int countOwners(std::shared_ptr<int> ptr) {
    return ptr.use_count();
}

// ============================================================
// TODO 6: convertToSmart
// ============================================================
// Convert a raw dynamically-allocated array to a unique_ptr<int[]>.
// After this, the smart pointer OWNS the memory.
// The caller should NOT delete the raw pointer anymore!
//
// If rawArray is nullptr or size <= 0, return an empty unique_ptr.
//
// Examples:
//   int* raw = new int[3]{10, 20, 30};
//   auto smart = convertToSmart(raw, 3);
//   // smart[0]==10, smart[1]==20, smart[2]==30
//   // DON'T delete raw anymore! smart owns it now.
//   // Memory freed automatically when smart goes out of scope.
//
//   auto empty = convertToSmart(nullptr, 5);
//   // empty == nullptr
//
// KEY CONCEPT: Migrating Legacy Code
//   Real-world C++ codebases often have old code using raw pointers.
//   When modernizing, you wrap raw pointers in smart pointers.
//   The smart pointer takes over the delete responsibility.
//
//   std::unique_ptr<int[]>(rawPtr)  // Wraps existing raw pointer
//
// WARNING: The raw pointer must have been allocated with new[]!
//   If it was allocated with new (no []), wrapping in unique_ptr<int[]>
//   would call delete[] on it, which is undefined behavior.
//
// Hint: Check for nullptr/invalid size. If valid, wrap it:
//       return std::unique_ptr<int[]>(rawArray);
//
// Return type: std::unique_ptr<int[]>
// Parameters: int* rawArray, int size
// Write the ENTIRE function below:
std::unique_ptr<int[]> convertToSmart(int* rawArray, int size) {
    if(rawArray == nullptr || size <= 0) return nullptr;
    return std::unique_ptr<int[]>(rawArray);
}

// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 12: Smart Pointers ===" << std::endl;
    std::cout << std::endl;

    // Test makeUnique
    std::cout << "--- makeUnique ---" << std::endl;
    auto p1 = makeUnique(42);
    std::cout << "makeUnique(42): " << *p1 << " (expected: 42)" << std::endl;

    // Test makeUniqueArray
    std::cout << "--- makeUniqueArray ---" << std::endl;
    auto arr = makeUniqueArray(3, 7);
    if (arr) {
        std::cout << "makeUniqueArray(3,7): {" << arr[0] << "," << arr[1] << "," << arr[2]
                  << "} (expected: {7,7,7})" << std::endl;
    }

    // Test transferOwnership
    std::cout << "--- transferOwnership ---" << std::endl;
    auto orig = std::make_unique<int>(99);
    auto moved = transferOwnership(orig);
    std::cout << "transferred: " << *moved << " (expected: 99)" << std::endl;
    std::cout << "original is null: " << (orig == nullptr ? "yes" : "no") << " (expected: yes)" << std::endl;

    // Test makeShared
    std::cout << "--- makeShared ---" << std::endl;
    auto sp = makeShared(42);
    std::cout << "makeShared(42): " << *sp << " count=" << sp.use_count() << " (expected: 42, count=1)" << std::endl;
    auto sp2 = sp;
    std::cout << "after copy: count=" << sp.use_count() << " (expected: 2)" << std::endl;

    // Test countOwners
    std::cout << "--- countOwners ---" << std::endl;
    auto cp = std::make_shared<int>(10);
    std::cout << "countOwners (1 owner): " << countOwners(cp) << " (expected: 2)" << std::endl;

    // Test convertToSmart
    std::cout << "--- convertToSmart ---" << std::endl;
    int* raw = new int[3]{100, 200, 300};
    auto smart = convertToSmart(raw, 3);
    if (smart) {
        std::cout << "convertToSmart: {" << smart[0] << "," << smart[1] << "," << smart[2]
                  << "} (expected: {100,200,300})" << std::endl;
    }

    return 0;
}
#endif
