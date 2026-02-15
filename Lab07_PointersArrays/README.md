# Lab 7: Pointers & Arrays

**Phase 2: Memory & Pointers** - The pointer-array connection

---

## Why This Lab?

In C++, arrays and pointers are deeply connected. When you pass an array to a function, it **decays** into a pointer to its first element. Understanding this connection is essential for working with C-style arrays and understanding how memory works at a low level.

---

## The Array-Pointer Connection

### Arrays Decay to Pointers

```cpp
int arr[5] = {10, 20, 30, 40, 50};

// These are the SAME:
int* ptr = arr;       // Array name decays to pointer
int* ptr = &arr[0];   // Explicitly get address of first element
```

### Pointer Arithmetic

Adding to a pointer advances it by **element size**, not bytes:

```cpp
int arr[5] = {10, 20, 30, 40, 50};
int* ptr = arr;     // Points to arr[0] (value 10)

ptr + 0  // Points to arr[0] (10)
ptr + 1  // Points to arr[1] (20) - advanced by sizeof(int), not 1 byte!
ptr + 2  // Points to arr[2] (30)

// These are equivalent:
arr[3]       // Array indexing
*(arr + 3)   // Pointer arithmetic + dereference
*(ptr + 3)   // Same thing through ptr variable
```

### Visual: How arr[i] Really Works

```
arr[i]  is secretly  *(arr + i)

Memory (int = 4 bytes):
  Address:  0x1000  0x1004  0x1008  0x100C  0x1010
  Value:      10      20      30      40      50
  Index:     [0]     [1]     [2]     [3]     [4]

  arr       = 0x1000 (address of first element)
  arr + 2   = 0x1008 (moved 2 ints forward = 8 bytes)
  *(arr + 2) = 30    (value at that address)
  arr[2]     = 30    (same thing!)
```

---

## Passing Arrays to Functions

When you pass an array, you're really passing a pointer:

```cpp
// These function signatures are IDENTICAL:
void process(int arr[], int size);    // Looks like array
void process(int* arr, int size);     // Actually a pointer

// The array doesn't know its own size!
// That's why we always pass size separately.
```

### Why Size is Needed

```cpp
void printArray(int* arr, int size) {
    // arr is just a pointer - it doesn't know how many elements!
    // We NEED size to know when to stop.
    for (int i = 0; i < size; i++) {
        std::cout << arr[i] << " ";
    }
}
```

### Java Comparison

```java
// Java: Arrays know their length
void process(int[] arr) {
    for (int i = 0; i < arr.length; i++) { ... }
}
```

```cpp
// C++: Must pass size separately
void process(int* arr, int size) {
    for (int i = 0; i < size; i++) { ... }
}
```

---

## Output Parameters via Pointers

When a function needs to return multiple values:

```cpp
// Can only return ONE value
int findMax(int* arr, int size);

// But using output pointers, return MANY values!
void findMinMax(int* arr, int size, int* outMin, int* outMax) {
    *outMin = arr[0];
    *outMax = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < *outMin) *outMin = arr[i];
        if (arr[i] > *outMax) *outMax = arr[i];
    }
}

// Caller:
int min, max;
findMinMax(arr, 5, &min, &max);  // Pass addresses of local vars
// min and max now contain results!
```

---

## Common Pitfalls

### Pitfall 1: Forgetting Size Parameter
```cpp
// WRONG: No way to know array length!
int sum(int* arr) {
    // How many elements? No idea!
}

// RIGHT: Always pass size
int sum(int* arr, int size) { ... }
```

### Pitfall 2: Going Out of Bounds
```cpp
int arr[5] = {1, 2, 3, 4, 5};
int* ptr = arr;

*(ptr + 5);  // OUT OF BOUNDS! arr only has indices 0-4
*(ptr - 1);  // OUT OF BOUNDS! Before the array
// No error message - just reads/writes random memory!
```

### Pitfall 3: Pointer vs Value Confusion
```cpp
int arr[] = {10, 20, 30};
int* found = findInArray(arr, 3, 20);

// found is a POINTER (address)
// *found is the VALUE at that address
std::cout << found;   // Prints address: 0x7fff1234
std::cout << *found;  // Prints value: 20
```

---

## Your Tasks

Implement 6 functions in `Lab.cpp`:

1. **sumArray** - Sum elements using pointer parameter
2. **findInArray** - Return pointer to element or nullptr
3. **reverseArray** - Reverse in place using pointer technique
4. **copyArray** - Copy from source to destination
5. **countOccurrences** - Count target in array via pointers
6. **findMinMax** - Return min and max via output pointers

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab07_PointersArrays

# Compile and run your code
g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram
.\myprogram.exe

# Run the automated tests
g++ -std=c++17 -Wall -Wextra TestRunner.cpp -o TestRunner
.\TestRunner.exe
```

---

## Mental Checklist

Before writing pointer/array code:

1. **Do I have the size?** Arrays don't know their own length
2. **Am I in bounds?** Never access `arr[size]` or beyond
3. **Pointer or value?** `ptr` = address, `*ptr` = value at address
4. **Returning a pointer?** Return `&arr[i]` or `arr + i`, not `arr[i]`
5. **Output parameters?** Write through pointers: `*outResult = value;`

---

## Book Reference

"The C++ Programming Language" (4th Edition):
- Chapter 7.3: Arrays
- Chapter 7.4: Pointers and Arrays

---

## What's Next?

Lab 8 introduces **dynamic memory** - using `new` and `delete` to allocate memory on the heap. This is where C++ diverges most from Java's automatic garbage collection.
