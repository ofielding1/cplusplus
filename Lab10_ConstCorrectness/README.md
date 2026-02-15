# Lab 10: Const Correctness

**Phase 2: Memory & Pointers** - Protecting data from accidental modification

---

## Why This Lab?

You've already been using `const` in your labs - every time you wrote `const std::string& text` as a parameter. Now we'll understand exactly what `const` means, why it matters, and all the places it can appear.

Const correctness is a key feature that separates C++ from most other languages. It catches bugs at **compile time** instead of runtime.

---

## The Core Idea

`const` means **"I promise not to modify this."** The compiler enforces the promise.

```cpp
const int x = 42;
x = 99;  // COMPILE ERROR! x is const
```

---

## const With Variables

```cpp
const int MAX_SIZE = 100;   // Constant value, can never change
const double PI = 3.14159;  // Mathematical constant

MAX_SIZE = 200;  // ERROR!
```

---

## const With References (Most Common)

### const Reference Parameters

```cpp
// GOOD: Promise not to modify the string
void print(const std::string& text) {
    std::cout << text;      // OK - reading
    // text += "!";          // ERROR - would modify!
}

// GOOD: Promise not to modify the vector
int sum(const std::vector<int>& vec) {
    int total = 0;
    for (int x : vec) total += x;  // OK - reading
    // vec.push_back(1);            // ERROR - would modify!
    return total;
}
```

### Why const& for Parameters?

```
Pass by value:     void f(string s)        // COPIES the string (slow for big strings)
Pass by ref:       void f(string& s)       // Fast, but caller worries you might modify it
Pass by const ref: void f(const string& s) // Fast AND safe - best of both worlds!
```

### The Rule of Thumb

| Type                             | How to Pass                           | Why                        |
|----------------------------------|---------------------------------------|----------------------------|
| `int`, `double`, `char`, `bool`  | By value: `int x`                     | Small, copying is cheap    |
| `std::string`, `std::vector`     | By const ref: `const std::string& s`  | Large, avoid expensive copy |
| Need to modify                   | By ref: `std::string& s`              | Must change the original   |

---

## const With Pointers

This is where const gets tricky. Read **right to left**:

```cpp
int x = 10;

// Pointer to const int: can't change the VALUE through pointer
const int* ptr1 = &x;
// *ptr1 = 20;   // ERROR! Value is const
ptr1 = nullptr;  // OK - pointer itself can change

// Const pointer to int: can't change WHERE pointer points
int* const ptr2 = &x;
*ptr2 = 20;      // OK - value can change
// ptr2 = nullptr;  // ERROR! Pointer is const

// Const pointer to const int: can't change either
const int* const ptr3 = &x;
// *ptr3 = 20;     // ERROR!
// ptr3 = nullptr;  // ERROR!
```

### Reading Trick: Right to Left

```
const int* ptr    ->  ptr is a pointer(*) to int that is const
                      "I can change where ptr points, but not the value there"

int* const ptr    ->  ptr is a const pointer(*) to int
                      "I can change the value, but not where ptr points"

const int* const  ->  ptr is a const pointer(*) to const int
                      "I can't change anything"
```

### Most Common: Pointer to Const

```cpp
// "I'll look but won't touch"
const int* findMax(const int* arr, int size);

// Returns const int* - caller can see the max but can't modify it
// Takes const int* - function won't modify the array
```

---

## const in Practice: What You've Already Used

Look at parameters from previous labs:

```cpp
// Lab 2a: Read-only access to vector
int findFirst(const std::vector<int>& vec, int target);

// Lab 4a: Read-only access to string
std::vector<int> histogram(const std::string& text);

// Lab 5a: Read-only access to string
bool isAnagram(const std::string& str1, const std::string& str2);

// Lab 7: Read-only access to array
int sumArray(const int* arr, int size);
```

Every `const` parameter was a promise: "this function reads but doesn't modify."

---

## Java Comparison

### Java: `final` Keyword

```java
final int x = 42;
// x = 99;  // Error

final String s = "hello";
// s = "world";  // Error - can't reassign
// BUT: if it were a mutable object, you could still modify its contents!

final List<Integer> list = new ArrayList<>();
list.add(1);  // ALLOWED! final only prevents reassignment, not modification!
```

### C++: `const` Is Stronger

```cpp
const std::vector<int> vec = {1, 2, 3};
// vec.push_back(4);  // ERROR! Can't modify contents
// vec[0] = 99;       // ERROR! Can't modify contents
// vec = otherVec;    // ERROR! Can't reassign

// C++ const prevents ALL modification, not just reassignment!
```

---

## Common Pitfalls

### Pitfall 1: Forgetting const on Read-Only Parameters
```cpp
// BAD: Why isn't this const? Are you going to modify text?
int countWords(std::string& text);

// GOOD: Clearly read-only
int countWords(const std::string& text);
```

### Pitfall 2: const Pointer vs Pointer to const
```cpp
const int* p1;    // Can't change value through p1 (most common)
int* const p2;    // Can't change where p2 points (rare)
// These are VERY different! Read right to left.
```

### Pitfall 3: Casting Away const (Don't!)
```cpp
const int x = 42;
int* ptr = (int*)&x;   // Casting away const - VERY BAD
*ptr = 99;              // Undefined behavior!
```

---

## Your Tasks

Implement 6 functions in `Lab.cpp`:

1. **sumVector** - Sum elements via const reference
2. **findElement** - Search array, return pointer-to-const
3. **countMatches** - Count occurrences via const reference
4. **maxElement** - Return pointer-to-const to largest element
5. **compareArrays** - Compare arrays via const pointers
6. **vectorToString** - Format vector as string (read-only access)

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab10_ConstCorrectness

# Compile and run your code
g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram
.\myprogram.exe

# Run the automated tests
g++ -std=c++17 -Wall -Wextra TestRunner.cpp -o TestRunner
.\TestRunner.exe
```

---

## Mental Checklist

When writing function signatures:

1. **Am I modifying this parameter?** No -> add `const`
2. **Is this a large type?** Yes -> pass by reference `&`
3. **Small type (int, char)?** -> pass by value (no `const&` needed)
4. **Returning a pointer?** Will caller modify through it? No -> return `const T*`
5. **Could I accidentally modify something?** Let the compiler catch it with `const`

---

## Book Reference

"The C++ Programming Language" (4th Edition):
- Chapter 7.5: const
- Chapter 12.2.1: Argument Passing

---

## What's Next?

You've completed the core of Phase 2! Labs 11-12 cover **Memory Debugging** and **Smart Pointers** - tools that make memory management less error-prone. Then it's on to Project 2 to put everything together!
