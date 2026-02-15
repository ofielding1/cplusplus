# Lab 9: References

**Phase 2: Memory & Pointers** - The safer alternative to pointers

---

## Why This Lab?

You've learned pointers - powerful but full of pitfalls (null dereference, dangling pointers, confusing syntax). References give you most of the power of pointers with much less risk. In modern C++, references are preferred over pointers whenever possible.

---

## What Is a Reference?

A reference is an **alias** - another name for an existing variable.

```cpp
int x = 42;
int& ref = x;    // ref is another name for x

std::cout << ref;  // Prints 42
ref = 99;          // Changes x to 99!
std::cout << x;    // Prints 99
```

**Think of it like a nickname**: if your name is "William" and your nickname is "Will", both refer to the same person. Calling "Will" and calling "William" reach the same person.

---

## References vs Pointers

| Feature         | Reference (`&`) | Pointer (`*`)            |
|-----------------|-----------------|--------------------------|
| Must initialize | Yes             | No                       |
| Can be null     | No              | Yes (`nullptr`)          |
| Can reassign    | No              | Yes                      |
| Syntax to use   | Just use it     | Must dereference (`*ptr`) |
| Syntax to pass  | `func(x)`       | `func(&x)`               |
| Safety          | Safer           | More flexible            |

### Side-by-Side Example

```cpp
// With pointers:
void incrementPtr(int* ptr) {
    if (ptr != nullptr) {    // Must check null!
        *ptr += 1;           // Must dereference!
    }
}
int x = 5;
incrementPtr(&x);           // Must take address!

// With references:
void incrementRef(int& ref) {
    ref += 1;                // Just use it directly!
}
int y = 5;
incrementRef(y);             // Just pass it!
```

---

## The Three Ways to Pass Parameters

### 1. Pass by Value (Copy)
```cpp
void addOne(int x) {
    x += 1;  // Modifies the COPY, not the original
}

int val = 5;
addOne(val);
// val is still 5!
```

### 2. Pass by Pointer
```cpp
void addOne(int* x) {
    *x += 1;  // Modifies the ORIGINAL through pointer
}

int val = 5;
addOne(&val);  // Must pass address
// val is now 6
```

### 3. Pass by Reference
```cpp
void addOne(int& x) {
    x += 1;  // Modifies the ORIGINAL through reference
}

int val = 5;
addOne(val);  // Just pass normally
// val is now 6
```

### When to Use Each

| Situation                | Method                          | Why                  |
|--------------------------|---------------------------------|----------------------|
| Small type, don't modify | Value (`int x`)                 | Fast, safe           |
| Large type, don't modify | Const ref (`const string& s`)   | Avoids expensive copy |
| Need to modify original  | Reference (`int& x`)            | Clean syntax         |
| Can be null/optional     | Pointer (`int* x`)              | Handles "no value"   |
| Dynamic memory           | Pointer (`int* p = new int`)    | Required for heap    |

---

## Returning References

A function can return a reference, giving direct access to an element:

```cpp
// SAFE: element outlives the function call
int& getElement(std::vector<int>& vec, int index) {
    return vec[index];  // vec exists outside this function
}

std::vector<int> v = {10, 20, 30};
getElement(v, 1) = 99;  // v is now {10, 99, 30}
```

```cpp
// DANGEROUS: local variable is destroyed!
int& bad() {
    int x = 42;
    return x;    // x is destroyed when function ends!
}               // Returned reference points to garbage!
```

**Rule**: Only return references to things that outlive the function call (container elements, class members, static variables).

---

## Java Comparison

```java
// Java: Objects are always passed "by reference" (sort of)
void modify(List<Integer> list) {
    list.add(42);  // Modifies the original list
}

// Java: Primitives are always passed by value
void modify(int x) {
    x = 99;  // Does nothing to original
}
```

```cpp
// C++: You choose!
void modifyRef(std::vector<int>& vec) {
    vec.push_back(42);  // Modifies original (reference)
}

void modifyCopy(std::vector<int> vec) {
    vec.push_back(42);  // Modifies COPY only (value)
}

void modifyVal(int& x) {
    x = 99;  // Modifies original! (C++ can do this, Java can't for primitives)
}
```

---

## Common Pitfalls

### Pitfall 1: Returning Reference to Local Variable
```cpp
int& bad() {
    int x = 42;
    return x;  // DANGER! x dies when function returns!
}
```

### Pitfall 2: Confusing & in Different Contexts
```cpp
int x = 5;
int& ref = x;     // DECLARATION: & means "reference type"
int* ptr = &x;    // EXPRESSION: & means "address of"

// They look the same but mean different things!
```

### Pitfall 3: Forgetting References Can't Be Null
```cpp
// Pointers can be null:
int* ptr = nullptr;  // OK

// References cannot:
int& ref = ???;      // Must refer to something!
// int& ref = nullptr;  // ERROR!
```

---

## Your Tasks

Implement 6 functions in `Lab.cpp`:

1. **tripleValue** - Modify an int through a reference
2. **swapValues** - Swap two ints via references (compare with Lab 6!)
3. **clampValue** - Clamp value to range via reference
4. **splitIntoParts** - Output parameters via references
5. **findLargest** - Return reference to largest element
6. **normalizeToSum** - Modify vector in place via reference

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab09_References

# Compile and run your code
g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram
.\myprogram.exe

# Run the automated tests
g++ -std=c++17 -Wall -Wextra TestRunner.cpp -o TestRunner
.\TestRunner.exe
```

---

## Mental Checklist

Before using references:

1. **Do I want to modify the original?** Use `&` (non-const reference)
2. **Do I just want to avoid copying?** Use `const &` (Lab 10!)
3. **Could the value be "nothing"?** Use a pointer instead (references can't be null)
4. **Am I returning a reference?** Make sure the referenced data outlives the function
5. **Is this a small type (int, char, bool)?** Pass by value instead - it's faster

---

## Book Reference

"The C++ Programming Language" (4th Edition):
- Chapter 7.7: References
- Chapter 12.2.1: Passing Arguments

---

## What's Next?

Lab 10 covers **const correctness** - using `const` to protect data from accidental modification. Combined with references, this is a cornerstone of safe, efficient C++ code.
