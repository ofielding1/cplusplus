# Lab 8: Dynamic Memory (new / delete)

**Phase 2: Memory & Pointers** - Managing heap memory manually

---

## Why This Lab?

In Java, you write `new int[5]` and never think about it again - the garbage collector handles cleanup. In C++, **there is no garbage collector**. Every `new` must have a matching `delete`, or you leak memory.

This lab teaches the fundamental skill of manual memory management.

---

## Stack vs Heap

### Stack Memory (Automatic)
```cpp
void function() {
    int x = 42;           // Stack: created here
    int arr[5] = {};      // Stack: created here
}                         // Stack: BOTH destroyed automatically
```
- Fast allocation
- Limited size (a few MB)
- Destroyed when scope ends
- Size must be known at compile time

### Heap Memory (Dynamic)
```cpp
void function() {
    int* x = new int(42);       // Heap: created
    int* arr = new int[5]();    // Heap: created
    // ... use them ...
    delete x;                    // Heap: YOU destroy it
    delete[] arr;                // Heap: YOU destroy it
}
```
- Slower allocation
- Large (GBs available)
- Persists until YOU delete it
- Size can be determined at runtime

---

## new and delete

### Single Values
```cpp
int* ptr = new int;       // Allocate, uninitialized (garbage value)
int* ptr = new int(42);   // Allocate and initialize to 42
int* ptr = new int{42};   // Same thing (C++11 style)

delete ptr;                // Free the memory
ptr = nullptr;             // Good practice: set to null after delete
```

### Arrays
```cpp
int* arr = new int[5];      // Allocate 5 ints (uninitialized!)
int* arr = new int[5]();    // Allocate 5 ints, all ZERO
int* arr = new int[5]{1,2,3,4,5};  // Initialize with values

delete[] arr;               // Free array memory (note the []!)
```

### The Golden Rules

| Allocation | Must Free With |
|------------|----------------|
| `new T`    | `delete ptr`   |
| `new T[n]` | `delete[] ptr` |

**Never mix them up!**
- `delete` on a `new[]` = undefined behavior (crash/corruption)
- `delete[]` on a `new` = undefined behavior (crash/corruption)

---

## Memory Leaks

A memory leak happens when you allocate memory but never free it:

```cpp
void leaky() {
    int* arr = new int[1000];
    // Oops, forgot delete[] arr!
}   // arr pointer is destroyed, but the 1000 ints stay on the heap forever!

// Call this function 1000 times = 4 MB wasted
```

### Common Leak Patterns

```cpp
// Leak 1: Forgot delete
void leak1() {
    int* p = new int(42);
    // Missing: delete p;
}

// Leak 2: Early return
void leak2() {
    int* p = new int[100];
    if (error) return;     // LEAK! Skipped the delete!
    delete[] p;
}

// Leak 3: Reassigning pointer
void leak3() {
    int* p = new int(1);
    p = new int(2);        // LEAK! Lost pointer to first allocation!
    delete p;              // Only frees the second one
}
```

---

## Java vs C++ Comparison

```java
// Java: Garbage collector handles everything
int[] arr = new int[1000];
arr = null;  // GC will eventually free the memory
// No manual cleanup needed!
```

```cpp
// C++: YOU are the garbage collector
int* arr = new int[1000];
// ... use arr ...
delete[] arr;  // YOU must free it
arr = nullptr; // Good practice
```

### Why No Garbage Collector in C++?

1. **Performance**: GC pauses can cause lag (bad for games, real-time systems)
2. **Control**: You decide exactly when memory is freed
3. **Deterministic**: Resources are freed immediately, not "eventually"
4. **But**: More responsibility = more potential for bugs

---

## Common Pitfalls

### Pitfall 1: Using Memory After Delete (Use-After-Free)
```cpp
int* p = new int(42);
delete p;
*p = 10;  // CRASH or silent corruption - p points to freed memory!
```

### Pitfall 2: Deleting the Same Memory Twice (Double Free)
```cpp
int* p = new int(42);
delete p;
delete p;  // CRASH! Already freed!
```

### Pitfall 3: Deleting Stack Memory
```cpp
int x = 42;
int* p = &x;
delete p;  // CRASH! x is on the stack, not the heap!
```

### Pitfall 4: Wrong delete Type
```cpp
int* arr = new int[5];
delete arr;    // WRONG! Should be delete[] arr;
```

---

## Your Tasks

Implement 6 functions in `Lab.cpp`:

1. **createInt** - Allocate a single int on the heap
2. **createArray** - Allocate and fill a heap array
3. **duplicateArray** - Deep copy an array to new heap memory
4. **createRange** - Create a sequential number array on the heap
5. **resizeArray** - Create a larger/smaller copy of an array
6. **mergeArrays** - Concatenate two arrays into a new heap array

**Important**: The TestRunner handles deleting the memory your functions allocate. In real code, the caller is always responsible for knowing when to delete.

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab08_DynamicMemory

# Compile and run your code
g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram
.\myprogram.exe

# Run the automated tests
g++ -std=c++17 -Wall -Wextra TestRunner.cpp -o TestRunner
.\TestRunner.exe
```

---

## Mental Checklist

Before writing dynamic memory code:

1. **Am I using `new` or `new[]`?** Know which delete to use later
2. **Who owns this memory?** Someone must be responsible for deleting it
3. **Could I return early?** Make sure delete still happens
4. **Am I reassigning a pointer?** Don't lose track of allocated memory
5. **Did I initialize?** `new int[5]` has garbage; `new int[5]()` has zeros

---

## Book Reference

"The C++ Programming Language" (4th Edition):
- Chapter 11.2: Free Store (new/delete)
- Chapter 11.2.1: Memory Management

---

## What's Next?

Lab 9 introduces **references** - a safer, simpler alternative to pointers for many common tasks. You'll see how references avoid many of the pitfalls of raw pointers.
