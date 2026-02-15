# Lab 6: Introduction to Pointers

**Phase 2: Memory & Pointers** - This is the biggest conceptual jump from Java!

---

## Why This Lab?

In Java, you never deal with memory addresses directly. The JVM handles everything behind the scenes. In C++, **you** have direct access to memory - and pointers are how you do it.

Understanding pointers is the foundation for:
- Dynamic memory allocation (Lab 8)
- Efficient function parameters
- Data structures (linked lists, trees)
- Understanding how computers actually work

---

## What Is a Pointer?

A pointer is a variable that stores a **memory address**.

```
Memory Layout:
  Address    Value
  0x1000     42      <-- int x = 42;
  0x1004     0x1000  <-- int* ptr = &x; (stores ADDRESS of x)
```

### The Three Key Operators

| Operator             | Name         | What It Does                      | Example      |
|----------------------|--------------|-----------------------------------|--------------|
| `*` (in declaration) | Pointer type | Declares a pointer                | `int* ptr;`  |
| `&`                  | Address-of   | Gets the address of a variable    | `ptr = &x;`  |
| `*` (in expression)  | Dereference  | Follows pointer to get/set value  | `*ptr = 10;` |

### Step-by-Step Example

```cpp
int x = 42;       // x is at address 0x1000, contains 42
int* ptr = &x;    // ptr is at address 0x1004, contains 0x1000

std::cout << x;    // Prints: 42
std::cout << &x;   // Prints: 0x1000 (address of x)
std::cout << ptr;  // Prints: 0x1000 (same address!)
std::cout << *ptr; // Prints: 42 (follows pointer to get value)

*ptr = 99;         // Changes the value AT 0x1000
std::cout << x;    // Prints: 99 (x changed because ptr pointed to it!)
```

---

## Java vs C++ Comparison

### Java: Everything is a reference (hidden pointer)
```java
String name = "hello";  // name is secretly a pointer to a String object
// You never see the pointer, Java hides it
```

### C++: You choose how to pass data
```cpp
int x = 42;        // Just a value - no pointer
int* ptr = &x;     // Explicit pointer - you see the address
int& ref = x;      // Reference (like Java) - alias for x
```

### The Swap Problem

```java
// Java: IMPOSSIBLE to swap primitives!
void swap(int a, int b) {
    int temp = a;  // Swaps copies, originals unchanged
    a = b;
    b = temp;
}
```

```cpp
// C++: Pointers make it possible!
void swap(int* a, int* b) {
    int temp = *a;  // Follow pointer to get value
    *a = *b;        // Write through pointer
    *b = temp;      // Originals are swapped!
}
```

---

## nullptr - The Null Pointer

A pointer that points to **nothing**.

```cpp
int* ptr = nullptr;  // Points to nothing

// DANGER: Dereferencing nullptr CRASHES your program!
// *ptr = 10;  // CRASH! Segmentation fault!

// SAFE: Always check first
if (ptr != nullptr) {
    *ptr = 10;  // Only access if valid
}
```

### Java Equivalent
```java
String s = null;              // Java null
if (s != null) s.length();    // Check before use

// C++ equivalent:
int* ptr = nullptr;           // C++ nullptr
if (ptr != nullptr) *ptr;     // Check before dereference
```

---

## Common Pitfalls

### Pitfall 1: Uninitialized Pointers
```cpp
int* ptr;      // DANGER: points to random address!
*ptr = 10;     // CRASH or silent corruption!

int* ptr = nullptr;  // SAFE: explicitly points to nothing
```

### Pitfall 2: Confusing & and *
```cpp
int x = 42;
int* ptr = &x;   // & gets ADDRESS of x

// & in declaration vs expression:
int& ref = x;    // & in TYPE means "reference" (Lab 9)
int* p = &x;     // & before VARIABLE means "address of"
```

### Pitfall 3: Pointer vs Value
```cpp
int x = 10, y = 20;
int* ptr = &x;

ptr = &y;    // Changes WHERE ptr points (now points to y)
*ptr = 99;   // Changes the VALUE at the address (y = 99)
// x is still 10!
```

---

## Your Tasks

Implement 6 functions in `Lab.cpp`:

1. **getValueAt** - Dereference a pointer to read a value
2. **setValueAt** - Write a value through a pointer
3. **swapViaPointers** - Swap two values using pointers
4. **findLarger** - Return a pointer to the larger value
5. **offsetValue** - Add to a value through a pointer
6. **safeRead** - Read from a pointer with nullptr safety

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab06_Pointers

# Compile and run your code
g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram
.\myprogram.exe

# Run the automated tests
g++ -std=c++17 -Wall -Wextra TestRunner.cpp -o TestRunner
.\TestRunner.exe
```

---

## Mental Checklist

Before writing pointer code, ask yourself:

1. **Am I reading or writing?** `*ptr` to read, `*ptr = val` to write
2. **Do I need the address or the value?** `&x` for address, `x` for value
3. **Could this pointer be null?** Check before dereferencing
4. **Am I returning a pointer?** Return the pointer variable, not `*ptr`
5. **Am I modifying through the pointer?** Use `*` on the left side of `=`

---

## Book Reference

"The C++ Programming Language" (4th Edition):
- Chapter 7.2: Pointers
- Chapter 7.3: Arrays
- Chapter 7.7: References

---

## What's Next?

Lab 7 explores the deep connection between **pointers and arrays** - in C++, arrays and pointers are closely linked, and understanding this relationship is key to working with C-style arrays.
