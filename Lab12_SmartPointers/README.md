# Lab 12: Smart Pointers

**Phase 2: Memory & Pointers** - Automatic memory management without a garbage collector

---

## Why This Lab?

Labs 8 and 11 showed how easy it is to make memory mistakes with raw `new`/`delete`. Smart pointers prevent ALL of those errors automatically. In modern C++, you should almost never write `new` or `delete` directly.

---

## The Two Smart Pointer Types

### unique_ptr - One Owner

```cpp
#include <memory>

// Create
auto p = std::make_unique<int>(42);  // No 'new' needed!

// Use (just like a raw pointer)
*p = 10;                     // Dereference
std::cout << *p;             // Read value
if (p != nullptr) { ... }   // Null check

// Automatic cleanup - no 'delete' needed!
// Memory freed when p goes out of scope
```

**Key rules:**
- Only ONE unique_ptr can own the memory
- Cannot be copied: `auto p2 = p;` is a **compile error**
- CAN be moved: `auto p2 = std::move(p);` transfers ownership

### shared_ptr - Many Owners

```cpp
auto p1 = std::make_shared<int>(42);
auto p2 = p1;   // OK! Now 2 owners
auto p3 = p1;   // OK! Now 3 owners

std::cout << p1.use_count();  // 3

// Memory freed when ALL copies are destroyed
```

**Key rules:**
- Multiple shared_ptrs can own the same memory
- Reference count tracks number of owners
- Memory freed when count reaches 0
- More overhead than unique_ptr (atomic operations)

---

## When to Use Which?

| Situation | Smart Pointer | Why |
|-----------|---------------|-----|
| Function creates and returns data | `unique_ptr` | Clear single owner |
| One object owns another | `unique_ptr` | Exclusive ownership |
| Multiple parts need the same data | `shared_ptr` | Shared ownership |
| Not sure? | `unique_ptr` | Start exclusive, upgrade if needed |

**Rule of thumb**: Start with `unique_ptr`. Only use `shared_ptr` if you truly need shared ownership.

---

## Smart Pointers vs Raw Pointers

### Before (Raw Pointers - Error Prone)
```cpp
int* create() {
    return new int(42);  // Who deletes this?
}

void use() {
    int* p = create();
    // ... do work ...
    if (error) return;    // LEAK! Forgot delete
    delete p;             // Must remember!
}
```

### After (Smart Pointers - Safe)
```cpp
std::unique_ptr<int> create() {
    return std::make_unique<int>(42);  // Ownership is clear
}

void use() {
    auto p = create();
    // ... do work ...
    if (error) return;    // No leak! Auto-deleted
    // No delete needed!
}
```

---

## Java Comparison

| Concept | Java | C++ |
|---------|------|-----|
| Create object | `new Object()` | `make_unique<Object>()` or `make_shared<Object>()` |
| Free memory | Garbage collector | Smart pointer destructor |
| Share reference | Just assign | `shared_ptr` (copy) |
| Transfer ownership | Not a concept | `std::move()` with `unique_ptr` |
| Null check | `obj != null` | `ptr != nullptr` |
| Reference count | Hidden (GC internal) | `shared_ptr::use_count()` |

**Key insight**: Java's references behave like `shared_ptr` -- multiple variables can point to the same object, and it's freed when all references are gone. But Java has no concept of exclusive ownership (`unique_ptr`).

---

## std::move Explained

```cpp
auto a = std::make_unique<int>(42);

// This does NOT copy. It MOVES (transfers ownership):
auto b = std::move(a);

// Now: b owns the memory, a is nullptr
// Think of it like handing someone a package:
// You no longer have it, they do.
```

Why can't unique_ptr be copied?
```cpp
auto a = std::make_unique<int>(42);
auto b = a;  // COMPILE ERROR!

// If this worked, both a and b would try to delete
// the same memory -> double-free crash!
// unique_ptr prevents this at compile time.
```

---

## Smart Pointer Arrays

```cpp
// Single object
auto p = std::make_unique<int>(42);     // delete called
// *p = 10;  // Access with *

// Array of objects
auto arr = std::make_unique<int[]>(5);  // delete[] called
// arr[0] = 10;  // Access with []

// Note: make_unique<int[]>(5) zero-initializes all elements
```

---

## Common Pitfalls

### Pitfall 1: Trying to Copy unique_ptr
```cpp
auto p1 = std::make_unique<int>(42);
auto p2 = p1;  // COMPILE ERROR! Can't copy unique_ptr

// Fix: use std::move
auto p2 = std::move(p1);  // OK - p1 is now nullptr
```

### Pitfall 2: Using .get() and Deleting
```cpp
auto p = std::make_unique<int>(42);
int* raw = p.get();  // Get raw pointer
delete raw;          // NO! Double-free when p is destroyed!

// .get() is for passing to functions that need raw pointers
// NEVER delete what .get() returns
```

### Pitfall 3: Forgetting #include <memory>
```cpp
// This won't compile without:
#include <memory>
// unique_ptr and shared_ptr live in this header
```

---

## Your Tasks

Implement 6 functions in `Lab.cpp`:

1. **makeUnique** - Create a unique_ptr holding a single int
2. **makeUniqueArray** - Create a unique_ptr holding an array filled with a value
3. **transferOwnership** - Move a unique_ptr from source to return value
4. **makeShared** - Create a shared_ptr holding a single int
5. **countOwners** - Return the reference count (teaches pass-by-value cost)
6. **convertToSmart** - Wrap a raw pointer in a unique_ptr

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab12_SmartPointers

# Compile and run your code
g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram
.\myprogram.exe

# Run the automated tests
g++ -std=c++17 -Wall -Wextra TestRunner.cpp -o TestRunner
.\TestRunner.exe
```

---

## Mental Checklist

When working with pointers:

1. **Am I using `new`?** Consider `make_unique` instead
2. **Who owns this memory?** One owner -> `unique_ptr`, many -> `shared_ptr`
3. **Am I passing a smart pointer?** Pass by `const&` unless transferring ownership
4. **Do I need the raw pointer?** Use `.get()` but never `delete` it
5. **Am I copying a unique_ptr?** Use `std::move` to transfer instead

---

## Book Reference

"The C++ Programming Language" (4th Edition):
- Chapter 34.3.1: unique_ptr
- Chapter 34.3.2: shared_ptr
- Chapter 5.2.1: Resource Management

---

## What's Next?

Congratulations -- you've completed Phase 2! You now understand C++'s memory model: raw pointers, dynamic allocation, references, const correctness, and smart pointers.

**Project 2** will put all of these skills together. You'll build a `DynamicArray` -- essentially your own mini `std::vector` -- combining everything you've learned about pointers, memory management, and safe coding patterns.

After that, **Phase 3** introduces Object-Oriented Programming in C++: classes, constructors, destructors, inheritance, and polymorphism.
