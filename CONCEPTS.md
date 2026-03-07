# C++ Core Concepts - Master Reference Guide

Welcome to C++! This guide serves as your roadmap through 37 labs that will take you from basic syntax to advanced C++ programming.

## About This Guide

This document complements your hands-on labs and Bjarne Stroustrup's "The C++ Programming Language" (4th Edition). As you progress through the labs, return here for quick reference and deeper conceptual understanding.

## C++ vs Java: The Big Picture

### What's Familiar
- Basic syntax (variables, loops, conditionals, functions)
- Object-oriented principles (classes, inheritance, polymorphism)
- Exception handling
- Similar standard library concepts (containers, algorithms)

### What's New and Different
- **No Garbage Collector**: You manage memory manually (but C++ gives you tools!)
- **Compiles to Machine Code**: No JVM - your code runs directly on hardware
- **Pointers & References**: Direct memory access and manipulation
- **Multiple Inheritance**: Classes can inherit from multiple parents
- **Templates**: More powerful than Java generics - Turing-complete at compile time!
- **Value Semantics**: Objects can be copied/moved efficiently
- **const Correctness**: Compiler-enforced immutability
- **RAII**: Resource Acquisition Is Initialization - automatic cleanup pattern
- **Header/Implementation Split**: Code organization across .h and .cpp files

### Why C++ is Different
1. **Performance**: No runtime overhead, direct hardware access, zero-cost abstractions
2. **Control**: You decide when and how memory is allocated/freed
3. **Multi-Paradigm**: Procedural, OOP, generic, and functional programming
4. **Deterministic Destruction**: Objects cleaned up immediately when they go out of scope
5. **Compile-Time Computation**: Templates can compute things at compile time

---

## Learning Path: 37 Labs in 6 Phases

### Phase 1: Quick Basics (Labs 1-5) ⭐ Easy - COMPLETE
- ✅ Lab 1: HelloWorld & Compilation
- ✅ Lab 2: Variables & Types
- ✅ Lab 3: Control Flow & Loops
- ✅ Lab 4: Functions & Overloading
- ✅ Lab 5: Arrays & Strings
- ✅ Project 1: Text Analyzer

**Goal**: Familiarize yourself with C++ syntax and how it differs from Java

### Phase 1a: Reinforcement Labs ⭐⭐ Medium - COMPLETE
- ✅ Lab1a: Boolean Logic (De Morgan's Law, AND vs OR)
- ✅ Lab2a: Loop Boundaries (Off-by-one, bounds checking)
- ✅ Lab3a: State Tracking (Proper variable usage)
- ✅ Lab4a: Edge Cases (Empty input, array initialization)
- ✅ Lab5a: Integration Challenge (All concepts combined)

**Goal**: Reinforce weak areas identified in Project 1 before moving to pointers

### Phase 2: Memory & Pointers (Labs 6-12) ⭐⭐ Medium - CURRENT
- ✅ Lab 6: Introduction to Pointers (*, &, nullptr basics)
- ✅ Lab 7: Pointers & Arrays (array decay, pointer arithmetic)
- ✅ Lab 8: Dynamic Memory (new/delete, heap allocation)
- ✅ Lab 9: References (aliases, pass-by-reference)
- Lab 10: Const Correctness (const&, pointer-to-const)
- Lab 11: Memory Debugging (safe patterns, bounds checking)
- Lab 12: Smart Pointers Intro (unique_ptr, shared_ptr)
- Project 2: Memory Manager (DynamicArray - mini std::vector)

**Goal**: Master C++'s memory model - this is the biggest difference from Java!

### Phase 3: OOP in C++ (Labs 13-18) ⭐⭐ Medium
- Lab 13: Classes & Objects
- Lab 14: Constructors & Destructors
- Lab 15: Rule of Three/Five
- Lab 16: Operator Overloading
- Lab 17: Inheritance & Polymorphism
- Lab 18: Interfaces & Multiple Inheritance

**Goal**: Learn how OOP works in C++ with manual resource management

### Phase 4: STL Containers (Labs 19-23) ⭐⭐ Medium
- Lab 19: std::vector
- Lab 20: std::string Deep Dive
- Lab 21: std::map & std::unordered_map
- Lab 22: std::set & Other Containers
- Lab 23: Iterators & Algorithms

**Goal**: Master the Standard Template Library - C++'s version of Java Collections

### Phase 5: Templates (Labs 24-27) ⭐⭐⭐ Hard
- Lab 24: Function Templates
- Lab 25: Class Templates
- Lab 26: Template Specialization
- Lab 27: Advanced Templates

**Goal**: Go beyond Java generics - templates are compile-time code generation

### Phase 6: Modern C++ (Labs 28-37) ⭐⭐⭐ Hard
- Lab 28: RAII & Resource Management
- Lab 29: Move Semantics Deep Dive
- Lab 30: Exception Handling
- Lab 31: File I/O
- Lab 32: Streams & Formatting
- Lab 33: Lambda Functions
- Lab 34: C++17 Features Part 1
- Lab 35: C++17 Features Part 2
- Lab 36: Namespaces & Organization
- Lab 37: Final Project (Custom Data Structure Library) ⭐⭐⭐⭐

**Goal**: Write modern, production-quality C++ code

---

## Core Concepts Deep Dive

### 1. Memory Model

#### The Stack
- **What**: Fast, automatic memory for local variables
- **Size**: Limited (typically a few MB)
- **Lifetime**: Variables destroyed when scope ends
- **Speed**: Very fast (just move stack pointer)
- **Java equivalent**: Local primitive variables

```cpp
void function() {
    int x = 42;        // Allocated on stack
    std::string name;  // Allocated on stack (even objects!)
} // x and name destroyed here automatically
```

#### The Heap (Free Store)
- **What**: Large pool of memory for dynamic allocation
- **Size**: Large (GBs available)
- **Lifetime**: Manual control (you allocate and free)
- **Speed**: Slower (requires memory manager)
- **Java equivalent**: All objects (but manual in C++!)

```cpp
void function() {
    int* ptr = new int(42);  // Allocated on heap
    delete ptr;               // Must manually free!
}
```

#### Key Differences from Java
- In Java: All objects on heap, primitives on stack
- In C++: **Everything can be on the stack!** Objects too!
- In Java: Garbage collector frees memory
- In C++: **You** free memory (or use RAII/smart pointers)

---

### 2. Pointers & References

#### Pointers
- **What**: Variables that store memory addresses
- **Syntax**: `int* ptr` (pointer to int)
- **Use**: Dynamic memory, arrays, optional values
- **Can be**: Null, reassigned, do pointer arithmetic

```cpp
int x = 10;
int* ptr = &x;    // ptr holds address of x
*ptr = 20;        // Dereference: change x to 20
ptr = nullptr;    // Can be null
```

#### References
- **What**: Aliases to existing variables
- **Syntax**: `int& ref` (reference to int)
- **Use**: Function parameters, avoid copies
- **Must be**: Initialized, can't be null, can't be reassigned

```cpp
int x = 10;
int& ref = x;     // ref is another name for x
ref = 20;         // x is now 20
// ref = y;       // This changes x's value, doesn't rebind ref!
```

#### When to Use Which?
- **References**: Function parameters (avoid copies), return values
- **Pointers**: Dynamic memory, optional values, containers of polymorphic objects

#### Function Parameters: Value vs Reference (IMPORTANT!)

**Pass by VALUE** - for small, cheap-to-copy types:
```cpp
void process(int x);        // int = 4 bytes, just copy it
void calc(double d);        // double = 8 bytes, still fine
void check(char c);         // char = 1 byte
void toggle(bool flag);     // bool = 1 byte
void use(int* ptr);         // pointer = 8 bytes, copy the address
```

**Pass by CONST REFERENCE** - for large types you only need to read:
```cpp
void print(const std::string& text);           // string can be huge
void analyze(const std::vector<int>& data);    // vector can be huge
void display(const MyClass& obj);              // custom objects
```

**Pass by REFERENCE** - when you need to modify the original:
```cpp
void increment(int& x) { x++; }                // modifies caller's variable
void populate(std::vector<int>& vec);          // fills caller's vector
```

**Why this matters**:
- Copying a `std::string` with 1 million characters = slow
- Copying a reference (pointer) = 8 bytes, always fast
- But for `int`? Copying is just as fast, no indirection overhead

**Rule of thumb**:
- Primitive types (`int`, `double`, `char`, `bool`, pointers) → pass by value
- Everything else → pass by `const&` (or `&` if you need to modify)

---

### 3. RAII (Resource Acquisition Is Initialization)

**The most important C++ idiom!**

#### The Problem
```cpp
void badFunction() {
    int* data = new int[100];
    // Do work...
    if (error) return;  // LEAK! Forgot to delete
    delete[] data;
}
```

#### The Solution: RAII
**Principle**: Acquire resources in constructor, release in destructor

```cpp
class SafeArray {
    int* data;
public:
    SafeArray(int size) : data(new int[size]) {}  // Acquire
    ~SafeArray() { delete[] data; }                // Release
};

void goodFunction() {
    SafeArray arr(100);  // Resource acquired
    // Do work...
    if (error) return;   // No leak! Destructor called automatically
} // Destructor called here - resource freed
```

#### Why This is Amazing
- **Automatic cleanup**: No `finally` blocks needed
- **Exception safe**: Resources freed even if exception thrown
- **Deterministic**: Cleanup happens immediately when scope ends
- **Composable**: RAII objects can contain other RAII objects

**Examples**: std::vector, std::string, std::unique_ptr, file handles, locks

---

### 4. Rule of Three/Five/Zero

When you manage resources (memory, files, sockets), follow these rules:

#### Rule of Zero (Preferred!)
**Don't manage resources manually - use std::vector, std::string, std::unique_ptr**
```cpp
class GoodClass {
    std::vector<int> data;  // Handles its own memory
    std::string name;       // Handles its own memory
    // Compiler-generated copy/move/destructor work perfectly!
};
```

#### Rule of Three (If you must manage resources)
**If you define one, define all three:**
1. Destructor
2. Copy constructor
3. Copy assignment operator

```cpp
class Array {
    int* data;
    int size;
public:
    ~Array() { delete[] data; }                              // 1. Destructor
    Array(const Array& other);                               // 2. Copy constructor
    Array& operator=(const Array& other);                    // 3. Copy assignment
};
```

#### Rule of Five (C++11+)
**Add move operations for efficiency:**
4. Move constructor
5. Move assignment operator

```cpp
class Array {
    // Rule of Three members...
    Array(Array&& other) noexcept;                           // 4. Move constructor
    Array& operator=(Array&& other) noexcept;                // 5. Move assignment
};
```

---

### 5. Templates (Generic Programming)

#### Not Just Java Generics!
- Java: Type erasure at runtime
- C++: Code generation at **compile time**

```cpp
// Function template
template<typename T>
T max(T a, T b) {
    return a > b ? a : b;
}

// Compiler generates separate functions:
int max(int, int);        // max<int>
double max(double, double); // max<double>
```

#### Template Metaprogramming
**Compute things at compile time!**
```cpp
template<int N>
struct Factorial {
    static const int value = N * Factorial<N-1>::value;
};

template<>
struct Factorial<0> {
    static const int value = 1;
};

int main() {
    int x = Factorial<5>::value;  // Computed at compile time: 120
}
```

---

### 6. Move Semantics

#### The Problem (Before C++11)
```cpp
std::vector<int> createVector() {
    std::vector<int> v(1000000);
    return v;  // Expensive copy!
}
```

#### The Solution: Move Semantics
```cpp
std::vector<int> createVector() {
    std::vector<int> v(1000000);
    return v;  // Move! Just steal v's internal pointer
}
```

#### Lvalues vs Rvalues
- **Lvalue**: Has a name, can take address: `int x = 5;` (x is lvalue)
- **Rvalue**: Temporary, no name: `int x = 5 + 3;` (5+3 is rvalue)

#### Move Constructor
```cpp
class Buffer {
    char* data;
    size_t size;
public:
    // Move constructor - steal resources from temporary
    Buffer(Buffer&& other) noexcept
        : data(other.data), size(other.size)
    {
        other.data = nullptr;  // Leave other in valid state
        other.size = 0;
    }
};
```

---

### 7. STL Architecture

The Standard Template Library has three main components:

#### Containers
Store collections of objects
- **Sequence**: vector, deque, list, array
- **Associative**: set, map, multiset, multimap
- **Unordered**: unordered_set, unordered_map
- **Adaptors**: stack, queue, priority_queue

#### Iterators
Generalized pointers that traverse containers
```cpp
std::vector<int> v = {1, 2, 3, 4, 5};
for (auto it = v.begin(); it != v.end(); ++it) {
    std::cout << *it << " ";  // Like pointer dereferencing
}
```

#### Algorithms
Generic functions that work with iterators
```cpp
std::vector<int> v = {5, 2, 8, 1, 9};
std::sort(v.begin(), v.end());           // Sort
auto it = std::find(v.begin(), v.end(), 8);  // Find
```

---

### 8. Exception Safety Guarantees

#### Three Levels

**1. Basic Guarantee**
- No resource leaks
- Objects in valid (but unspecified) state
- Example: Vector might be partially sorted

**2. Strong Guarantee (Commit or Rollback)**
- Operation succeeds completely OR
- No changes made (rollback)
- Example: push_back either adds element or doesn't change vector

**3. No-throw Guarantee**
- Operation never throws
- Mark with `noexcept`
- Example: Destructors, move constructors, swap

```cpp
class SafeClass {
public:
    // Strong guarantee - either completes or no change
    void push(const T& value);

    // No-throw guarantee - never throws
    ~SafeClass() noexcept;
    void swap(SafeClass& other) noexcept;
};
```

---

### 9. C++17 Features

#### std::optional
Handle optional values without pointers
```cpp
std::optional<std::string> findName(int id) {
    if (exists(id)) return getName(id);
    return std::nullopt;  // No value
}

auto name = findName(42);
if (name) {  // or name.has_value()
    std::cout << *name;
}
```

#### std::variant
Type-safe union
```cpp
std::variant<int, double, std::string> value;
value = 42;           // Holds int
value = 3.14;         // Now holds double
value = "hello";      // Now holds string
```

#### Structured Bindings
Unpack tuples/pairs/structs easily
```cpp
std::map<std::string, int> ages;
for (const auto& [name, age] : ages) {  // C++17!
    std::cout << name << " is " << age << std::endl;
}
```

---

### 10. Best Practices

#### const Correctness
```cpp
class Point {
    int x, y;
public:
    int getX() const { return x; }  // Won't modify object
    void setX(int value) { x = value; }  // Can modify
};

void print(const Point& p) {  // Won't modify argument
    std::cout << p.getX();     // OK - getX() is const
    // p.setX(5);              // ERROR - setX() isn't const
}
```

#### Prefer Modern C++
- Use `auto` for type inference
- Use `nullptr` instead of `NULL` or `0`
- Use `{}` initialization: `int x{42};`
- Use range-based for loops
- Use smart pointers instead of raw `new`/`delete`
- Use `override` keyword for virtual functions

#### Naming Conventions
- Classes: `PascalCase` or `snake_case`
- Functions: `camelCase` or `snake_case`
- Constants: `UPPER_CASE` or `kPascalCase`
- Members: `m_snake_case` or `trailing_underscore_`

---

## Book Reading Guide

Each lab references specific chapters from "The C++ Programming Language" (4th Edition). Follow this pattern:

1. **Before the lab**: Skim relevant chapters for overview
2. **During the lab**: Reference specific sections as needed
3. **After the lab**: Read thoroughly for deep understanding
4. **Going deeper**: Explore cross-references and related topics

---

## What's Next?

Start with **Lab 1: HelloWorld** - your first C++ program!

Each lab folder contains:
- `Lab.cpp` - Your coding workspace with inline TODOs
- `TestRunner.cpp` - Automated tests (run to check your work)
- `README.md` - Detailed guide with examples

**Compilation**: `g++ -std=c++17 -Wall -Wextra Lab.cpp TestRunner.cpp -o test && ./test`

Good luck, and enjoy the journey into C++!
