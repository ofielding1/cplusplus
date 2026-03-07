#include <iostream>
#include <string>

// ================================================================
// Project 2: Memory Manager - DynamicArray
// ================================================================
// Build your own mini std::vector! This project combines EVERYTHING
// from Phase 2: pointers, pointer arithmetic, dynamic memory,
// references, const correctness, and safe memory patterns.
//
// You'll work with a DynamicArray struct that manages:
//   - A heap-allocated array of ints (data)
//   - The number of elements stored (size)
//   - The total allocated capacity (capacity)
//
// KEY CONCEPTS TESTED:
//   Lab 6:  Pointers (data is a pointer, dereferencing)
//   Lab 7:  Pointer arithmetic (shifting elements)
//   Lab 8:  new/delete (heap allocation)
//   Lab 9:  References (DynamicArray& parameters)
//   Lab 10: Const correctness (const DynamicArray& for read-only)
//   Lab 11: Safe patterns (null checks, bounds checking)
//   Lab 12: Smart pointers (understanding what vector does internally)
//
// HOW std::vector WORKS INTERNALLY:
//   When you push_back and the array is full:
//   1. Allocate a BIGGER array (usually 2x capacity)
//   2. Copy all elements from old to new
//   3. Delete the old array
//   4. Point to the new array
//   This is exactly what you'll implement!
//
// WHY FREE FUNCTIONS, NOT A CLASS?
//   Classes are Phase 3 (Labs 13-18). For now, we use a struct
//   for the data and free functions to operate on it.
//   This is actually how C programs are structured!
// ================================================================

// The struct that holds our dynamic array data
struct DynamicArray {
    int* data;      // Heap-allocated array of ints
    int size;       // Number of elements currently stored
    int capacity;   // Total allocated space
};

// ============================================================
// TODO 1: init
// ============================================================
// Initialize a DynamicArray.
// Allocate an array of initialCapacity ints on the heap.
// Set size to 0, capacity to initialCapacity.
// If initialCapacity <= 0, default to 4.
//
// Examples:
//   DynamicArray arr;
//   init(arr);           // data points to heap[4], size=0, capacity=4
//   init(arr, 10);       // data points to heap[10], size=0, capacity=10
//   init(arr, 0);        // data points to heap[4], size=0, capacity=4 (default)
//
// KEY CONCEPT: This is what std::vector's constructor does.
//   It allocates initial storage but starts with size 0.
//   capacity = how much SPACE you have
//   size = how many elements you've STORED
//
// Hint: Handle invalid capacity (set to 4).
//       Allocate with new int[capacity]().
//       Set size = 0, capacity = whatever you allocated.
//
// Return type: void
// Parameters: DynamicArray& arr, int initialCapacity = 4
// Write the ENTIRE function below:
void init(DynamicArray& arr, int initialCapacity = 4) {
    // TODO: implement this function
    if(initialCapacity <= 0){
        initialCapacity = 4;
    }
    arr.data = new int[initialCapacity];
    arr.size = 0;
    arr.capacity = initialCapacity;
}

// ============================================================
// TODO 2: destroy
// ============================================================
// Free all memory and reset the DynamicArray to empty state.
// Set data to nullptr, size to 0, capacity to 0.
// Safe to call multiple times (double-destroy should not crash).
//
// Examples:
//   DynamicArray arr;
//   init(arr);
//   destroy(arr);   // data=nullptr, size=0, capacity=0
//   destroy(arr);   // Safe! Already destroyed
//
// KEY CONCEPT: This is what std::vector's destructor does.
//   In a class, this would be the ~DynamicArray() destructor.
//   For now, we call it manually.
//
// Hint: delete[] data; data = nullptr; size = 0; capacity = 0;
//       delete[] nullptr is safe (does nothing).
//
// Return type: void
// Parameter: DynamicArray& arr
// Write the ENTIRE function below:
void destroy(DynamicArray& arr) {
    delete[] arr.data;
    arr.data = nullptr;
    arr.size = 0;
    arr.capacity = 0;
}

// ============================================================
// TODO 3: pushBack
// ============================================================
// Add an element to the END of the array.
// If the array is full (size == capacity), GROW it first:
//   1. Double the capacity (if capacity is 0, set to 4)
//   2. Allocate new array with the new capacity
//   3. Copy all existing elements to the new array
//   4. Delete the old array
//   5. Update data to point to the new array
//   6. Update capacity
// Then add the new element at index [size] and increment size.
//
// Examples:
//   DynamicArray arr;
//   init(arr, 2);        // capacity=2, size=0
//   pushBack(arr, 10);   // data={10}, size=1, capacity=2
//   pushBack(arr, 20);   // data={10,20}, size=2, capacity=2
//   pushBack(arr, 30);   // GROW! data={10,20,30}, size=3, capacity=4
//
// KEY CONCEPT: Amortized O(1) Insertion
//   Most push_backs are O(1) - just write to next slot.
//   Occasionally you need to grow (O(n) copy), but doubling
//   means it happens less and less frequently.
//   This is the key insight behind std::vector's performance!
//
// Hint: Check if size == capacity. If so, grow:
//       newCapacity = (capacity == 0) ? 4 : capacity * 2;
//       Allocate new array, copy elements, delete old, update fields.
//       Then: data[size] = value; size++;
//
// Return type: void
// Parameters: DynamicArray& arr, int value
// Write the ENTIRE function below:
void pushBack(DynamicArray& arr, int value) {
    if(arr.size == arr.capacity){
        int newCapacity = (arr.capacity == 0) ? 4 : arr.capacity * 2;
        int* newData = new int[newCapacity];
        for(int i = 0; i < arr.size; i++){
            newData[i] = arr.data[i];
        }
        delete[] arr.data;
        arr.data = newData;
        arr.capacity = newCapacity;
    }
    arr.data[arr.size] = value;
    arr.size++;

}

// ============================================================
// TODO 4: popBack
// ============================================================
// Remove and return the LAST element.
// Decrement size. Do NOT shrink capacity (leave the space).
// If the array is empty (size == 0), return -1.
//
// Examples:
//   DynamicArray arr;
//   init(arr);
//   pushBack(arr, 10);
//   pushBack(arr, 20);
//   popBack(arr)  -> 20, size is now 1
//   popBack(arr)  -> 10, size is now 0
//   popBack(arr)  -> -1  (empty!)
//
// KEY CONCEPT: Size vs Capacity
//   popBack only decrements size. The capacity stays the same.
//   The old value is still in memory but we don't consider it
//   "in the array" anymore. This is how std::vector works too.
//
// Hint: Check for empty. If not empty, decrement size first,
//       then return data[size] (which is now the removed element).
//       Or save data[size-1], decrement, return saved.
//
// Return type: int
// Parameter: DynamicArray& arr
// Write the ENTIRE function below:
int popBack(DynamicArray& arr) {
    if(arr.size == 0) return -1;
    arr.size--;
    return arr.data[arr.size];
}

// ============================================================
// TODO 5: get
// ============================================================
// Return the element at the given index.
// If index is out of bounds (< 0 or >= size), return -1.
//
// Examples:
//   DynamicArray arr;
//   init(arr);
//   pushBack(arr, 10);
//   pushBack(arr, 20);
//   get(arr, 0)   -> 10
//   get(arr, 1)   -> 20
//   get(arr, 2)   -> -1  (out of bounds)
//   get(arr, -1)  -> -1  (out of bounds)
//
// KEY CONCEPT: const DynamicArray&
//   This function takes a CONST reference. It promises not to
//   modify the array. This is Lab 10 const correctness in action.
//   The compiler will catch any accidental modifications.
//
// Hint: Bounds check first, then return data[index].
//
// Return type: int
// Parameter: const DynamicArray& arr, int index
// Write the ENTIRE function below:
int get(const DynamicArray& arr, int index) {
    if(index >= 0 && arr.size > index){
        return arr.data[index];
    }
    return -1;
}

// ============================================================
// TODO 6: set
// ============================================================
// Set the element at the given index to value.
// Return true if successful, false if index is out of bounds.
//
// Examples:
//   DynamicArray arr;
//   init(arr);
//   pushBack(arr, 10);
//   pushBack(arr, 20);
//   set(arr, 0, 99)  -> true,  data={99, 20}
//   set(arr, 5, 99)  -> false  (out of bounds)
//   set(arr, -1, 99) -> false  (out of bounds)
//
// Hint: Same bounds check as get, but modify data[index].
//
// Return type: bool
// Parameters: DynamicArray& arr, int index, int value
// Write the ENTIRE function below:
bool set(DynamicArray& arr, int index, int value) {
    if(index >= 0 && arr.size > index){
        arr.data[index] = value;
        return true;
    }
    return false;

}

// ============================================================
// TODO 7: find
// ============================================================
// Find the first occurrence of value in the array.
// Return the index, or -1 if not found.
//
// Examples:
//   DynamicArray arr;
//   init(arr);
//   pushBack(arr, 10);
//   pushBack(arr, 20);
//   pushBack(arr, 10);
//   find(arr, 20)  -> 1
//   find(arr, 10)  -> 0  (returns FIRST occurrence)
//   find(arr, 99)  -> -1 (not found)
//
// Hint: Loop through data[0] to data[size-1], return index on match.
//
// Return type: int
// Parameters: const DynamicArray& arr, int value
// Write the ENTIRE function below:
int find(const DynamicArray& arr, int value) {
    for(int i = 0; i < arr.size; i++) {
        if(arr.data[i] == value){
            return i;
        }
    }
    return -1;
    
}

// ============================================================
// TODO 8: toString
// ============================================================
// Format the array as a string: "[1, 2, 3]"
// Empty array returns "[]".
//
// Examples:
//   DynamicArray arr;
//   init(arr);
//   toString(arr)            -> "[]"
//   pushBack(arr, 10);
//   toString(arr)            -> "[10]"
//   pushBack(arr, 20);
//   pushBack(arr, 30);
//   toString(arr)            -> "[10, 20, 30]"
//
// KEY CONCEPT: The Trailing Delimiter Problem
//   When joining with ", " you need to handle the first/last
//   element differently. Either skip the delimiter for the first,
//   or don't add it after the last.
//
// JAVA COMPARISON:
//   This is like ArrayList.toString() which returns "[1, 2, 3]".
//
// Hint: Start with "[". Loop through elements, adding
//       std::to_string(data[i]). Add ", " between elements
//       (not after the last one). End with "]".
//
// Return type: std::string
// Parameter: const DynamicArray& arr
// Write the ENTIRE function below:
std::string toString(const DynamicArray& arr) {
    if(arr.size <= 0){
        return "[]";
    }
    std::string returnString = "[";
    for(int i = 0; i < arr.size; i++){
        returnString += std::to_string(arr.data[i]);
        if(i < arr.size - 1){ // last element
            returnString += ", ";
        }
    }
    returnString += "]";
    return returnString;
}

// ============================================================
// TODO 9: insertAt
// ============================================================
// Insert a value at the given index, shifting elements right.
// If the array is full, grow it first (same as pushBack).
// If index < 0 or index > size, do nothing.
// Note: index == size is valid (same as pushBack).
//
// Examples:
//   DynamicArray arr;
//   init(arr);
//   pushBack(arr, 10);
//   pushBack(arr, 30);
//   insertAt(arr, 1, 20);    // data={10, 20, 30}, size=3
//   insertAt(arr, 0, 5);     // data={5, 10, 20, 30}, size=4
//   insertAt(arr, 4, 40);    // data={5, 10, 20, 30, 40}, size=5 (insert at end)
//   insertAt(arr, -1, 99);   // Do nothing (invalid index)
//   insertAt(arr, 100, 99);  // Do nothing (invalid index)
//
// KEY CONCEPT: Shifting Elements
//   To insert at index 1 in {10, 30}:
//     Before: [10] [30] [ ]
//     Shift right from index 1: [10] [ ] [30]
//     Insert: [10] [20] [30]
//
//   IMPORTANT: Shift from RIGHT TO LEFT to avoid overwriting!
//   Loop from size-1 down to index, moving each element right.
//
// Hint: Check bounds. Grow if needed (size == capacity).
//       Shift elements from right to left: data[i+1] = data[i].
//       Set data[index] = value. Increment size.
//
// Return type: void
// Parameters: DynamicArray& arr, int index, int value
// Write the ENTIRE function below:
void insertAt(DynamicArray& arr, int index, int value) {
    if(index < 0 || index > arr.size) return;
    if(arr.size == arr.capacity){
        int newCapacity = (arr.capacity == 0) ? 4 : arr.capacity * 2;
        int* newData = new int[newCapacity];
        for(int i = 0; i < arr.size; i++){
            newData[i] = arr.data[i];
        }
        delete[] arr.data;
        arr.data = newData;
        arr.capacity = newCapacity;
    }
    for(int i = arr.size - 1; i >= index; i--){
        arr.data[i+1] = arr.data[i]; //adds value at index
    }
    arr.data[index] = value; //adds value at index
    arr.size++;

}

// ============================================================
// TODO 10: removeAt
// ============================================================
// Remove the element at the given index, shifting elements left.
// Decrement size. If index is out of bounds, do nothing.
//
// Examples:
//   DynamicArray arr;
//   init(arr);
//   pushBack(arr, 10);
//   pushBack(arr, 20);
//   pushBack(arr, 30);
//   removeAt(arr, 1);    // data={10, 30}, size=2
//   removeAt(arr, 0);    // data={30}, size=1
//   removeAt(arr, 5);    // Do nothing (out of bounds)
//
// KEY CONCEPT: Shifting Elements Left
//   To remove index 1 from {10, 20, 30}:
//     Before: [10] [20] [30]
//     Shift left from index 1: [10] [30] [30]
//     Decrement size: [10] [30]  (the extra 30 is "gone")
//
//   Shift from LEFT TO RIGHT: data[i] = data[i+1]
//   Loop from index to size-2.
//
// Hint: Check bounds. Shift elements left. Decrement size.
//
// Return type: void
// Parameters: DynamicArray& arr, int index
// Write the ENTIRE function below:
void removeAt(DynamicArray& arr, int index) {
    if(index < 0 || index >= arr.size) return;
    for(int i = index; i < arr.size - 1; i++){
        arr.data[i] = arr.data[i+1];
    }
    arr.size--;
}

// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Project 2: Memory Manager ===" << std::endl;
    std::cout << std::endl;

    // Basic usage
    DynamicArray arr;
    init(arr);

    std::cout << "--- pushBack & toString ---" << std::endl;
    std::cout << "Empty: " << toString(arr) << " (expected: [])" << std::endl;

    pushBack(arr, 10);
    pushBack(arr, 20);
    pushBack(arr, 30);
    std::cout << "After push 10,20,30: " << toString(arr) << " (expected: [10, 20, 30])" << std::endl;

    std::cout << "--- get & set ---" << std::endl;
    std::cout << "get(0): " << get(arr, 0) << " (expected: 10)" << std::endl;
    set(arr, 0, 99);
    std::cout << "After set(0,99): " << toString(arr) << " (expected: [99, 20, 30])" << std::endl;

    std::cout << "--- popBack ---" << std::endl;
    int popped = popBack(arr);
    std::cout << "popBack: " << popped << " (expected: 30)" << std::endl;
    std::cout << "After pop: " << toString(arr) << " (expected: [99, 20])" << std::endl;

    std::cout << "--- find ---" << std::endl;
    std::cout << "find(20): " << find(arr, 20) << " (expected: 1)" << std::endl;
    std::cout << "find(99): " << find(arr, 99) << " (expected: 0)" << std::endl;
    std::cout << "find(50): " << find(arr, 50) << " (expected: -1)" << std::endl;

    std::cout << "--- insertAt ---" << std::endl;
    set(arr, 0, 10);
    pushBack(arr, 30);
    std::cout << "Before insert: " << toString(arr) << std::endl;
    insertAt(arr, 1, 20);
    std::cout << "insertAt(1, 20): " << toString(arr) << " (expected: [10, 20, 20, 30])" << std::endl;

    std::cout << "--- removeAt ---" << std::endl;
    removeAt(arr, 1);
    std::cout << "removeAt(1): " << toString(arr) << " (expected: [10, 20, 30])" << std::endl;

    destroy(arr);
    std::cout << std::endl << "Done! Memory cleaned up." << std::endl;

    return 0;
}
#endif
