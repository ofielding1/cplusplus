# Lab 11: Memory Debugging

**Phase 2: Memory & Pointers** - Building safe memory patterns

---

## Why This Lab?

In Java, the garbage collector prevents memory errors. In C++, **you** are responsible. Memory bugs are the #1 source of crashes and security vulnerabilities in C/C++ programs. This lab teaches you to recognize common memory errors and write defensive code that prevents them.

---

## The Four Deadly Memory Bugs

### 1. Memory Leak - Forgetting to Free

```cpp
void leaky() {
    int* p = new int(42);
    // Oops! Never called delete
} // p is destroyed (it's on the stack), but the heap memory is LOST forever
```

**Java equivalent**: Impossible! GC handles it.

### 2. Use-After-Free - Using Deleted Memory

```cpp
int* p = new int(42);
delete p;          // Memory freed
std::cout << *p;   // UNDEFINED BEHAVIOR! p is a "dangling pointer"
```

**Java equivalent**: Impossible! GC only frees when no references remain.

### 3. Double-Free - Deleting Twice

```cpp
int* p = new int(42);
delete p;    // OK
delete p;    // CRASH! Already freed
```

**Java equivalent**: Impossible! GC handles it.

### 4. Buffer Overflow - Writing Past the End

```cpp
int* arr = new int[3];  // Indices 0, 1, 2
arr[5] = 99;             // UNDEFINED BEHAVIOR! No bounds checking
```

**Java equivalent**: `ArrayIndexOutOfBoundsException` -- Java checks for you.

---

## The Safety Patterns

### Pattern 1: Null After Delete

```cpp
int* p = new int(42);
delete p;
p = nullptr;     // NOW it's safe

// Later...
delete p;        // Safe! delete nullptr does nothing
if (p != nullptr) {
    *p = 10;     // This block won't execute
}
```

### Pattern 2: Check Before Use

```cpp
void process(int* ptr) {
    if (ptr == nullptr) {
        return;  // Don't crash!
    }
    *ptr += 1;   // Safe - we checked
}
```

### Pattern 3: Bounds Checking

```cpp
void safeSet(int* arr, int size, int index, int value) {
    if (index >= 0 && index < size) {
        arr[index] = value;  // Safe - checked bounds
    }
}
```

### Pattern 4: Reference to Pointer

```cpp
// To modify the CALLER'S pointer, take it by reference:
void cleanup(int*& ptr) {
    delete ptr;
    ptr = nullptr;  // Modifies caller's pointer!
}
```

---

## Java vs C++ Memory Safety

| Feature | Java | C++ |
|---------|------|-----|
| Memory allocation | `new` (GC frees) | `new` (YOU must `delete`) |
| Null access | `NullPointerException` | Undefined behavior (crash) |
| Array bounds | `ArrayIndexOutOfBoundsException` | Silent corruption or crash |
| Double-free | Impossible | Crash or corruption |
| Dangling pointers | Impossible | Common bug |
| Memory leaks | Rare (GC catches most) | Common without RAII |

---

## Common Pitfalls

### Pitfall 1: Forgetting to Null After Delete
```cpp
int* p = new int(42);
delete p;
// p still holds the old address! It's a dangling pointer
*p = 10;  // CRASH - use-after-free
```

### Pitfall 2: Shallow Copy of Pointers
```cpp
int* a = new int[3]{1, 2, 3};
int* b = a;      // b points to SAME memory as a
delete[] a;
b[0] = 99;       // CRASH - b is now dangling too!
```

### Pitfall 3: Using delete Instead of delete[]
```cpp
int* arr = new int[10];
delete arr;       // WRONG! Must use delete[] for arrays
delete[] arr;     // CORRECT
```

---

## Your Tasks

Implement 6 functions in `Lab.cpp`:

1. **safeCopy** - Copy array elements with bounds checking
2. **safeNew** - Allocate and zero-initialize, handle invalid sizes
3. **safeDelete** - Delete and null-out a pointer
4. **safeDeleteArray** - Delete array and reset both pointer and size
5. **safeResize** - Grow or shrink a dynamic array safely
6. **diagnosePointer** - Check if a pointer is null, valid, or out of bounds

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab11_MemoryDebugging

# Compile and run your code
g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram
.\myprogram.exe

# Run the automated tests
g++ -std=c++17 -Wall -Wextra TestRunner.cpp -o TestRunner
.\TestRunner.exe
```

---

## Mental Checklist

Before using any pointer:

1. **Is it null?** Check before dereferencing
2. **Is it valid?** Make sure it hasn't been deleted
3. **Is it in bounds?** Check index before accessing array elements
4. **Who owns it?** Someone must be responsible for deleting it
5. **Did I null it?** After delete, set to nullptr

---

## Book Reference

"The C++ Programming Language" (4th Edition):
- Chapter 11.2: Free Store (new/delete)
- Chapter 34.3: Memory Debugging

---

## What's Next?

Lab 12 introduces **Smart Pointers** -- C++'s answer to all these problems. `unique_ptr` and `shared_ptr` automatically delete memory when it's no longer needed. No more manual delete, no more leaks, no more double-free. The safety patterns you learned here are exactly what smart pointers do internally!
