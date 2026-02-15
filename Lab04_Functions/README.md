# Lab 4: Functions & Overloading

Welcome to Lab 4! Functions in C++ are similar to Java methods, but with some powerful additions like default parameters and pass-by-reference.

## What You'll Learn
- Function definition and declaration
- Return types and parameters
- Default parameters (not available in Java!)
- Function overloading
- Pass-by-value vs pass-by-reference
- Const references for efficiency
- Using references to "return" multiple values

## Book Reading
**Before starting**:
- **Chapter 12.1**: Function Declarations (pp. 305-310)
- **Chapter 12.3**: Argument Passing (pp. 318-323)

**Focus on**: Function signatures, default arguments, pass-by-reference semantics

**After completing**: Read Chapter 12 more thoroughly for advanced topics like inline functions

---

## Function Basics

### Defining a Function

```cpp
// return_type function_name(parameter_type parameter_name)
int square(int n) {
    return n * n;
}

double calculateArea(double width, double height) {
    return width * height;
}

void sayHello() {  // void = no return value
    std::cout << "Hello!" << std::endl;
}
```

### Calling Functions

```cpp
int result = square(5);           // result = 25
double area = calculateArea(4.0, 5.0);  // area = 20.0
sayHello();                       // prints "Hello!"
```

---

## Default Parameters

**This is something Java doesn't have!**

In C++, you can give parameters default values:

```cpp
std::string greet(std::string name = "World") {
    return "Hello, " + name + "!";
}

// Call with or without argument:
greet();          // Returns "Hello, World!"
greet("Alice");   // Returns "Hello, Alice!"
```

### Rules for Default Parameters

1. **Default params must be at the END** of the parameter list:

```cpp
// GOOD
void func(int a, int b, int c = 10);
void func(int a, int b = 5, int c = 10);

// BAD - won't compile!
void func(int a = 1, int b, int c);  // Error: non-default after default
```

2. **Once you use a default, all following params must have defaults**:

```cpp
// GOOD
void draw(int x, int y, int width = 100, int height = 100);

// Calling:
draw(0, 0);            // width=100, height=100
draw(0, 0, 50);        // width=50, height=100
draw(0, 0, 50, 75);    // width=50, height=75
```

---

## Function Overloading

Same function name, different parameters = overloading.
The compiler picks the right one based on arguments.

```cpp
// Three different "add" functions
int add(int a, int b) {
    return a + b;
}

int add(int a, int b, int c) {  // Different NUMBER of params
    return a + b + c;
}

double add(double a, double b) {  // Different TYPE of params
    return a + b;
}

// Compiler picks the right one:
add(2, 3);        // Calls int add(int, int) -> 5
add(1, 2, 3);     // Calls int add(int, int, int) -> 6
add(1.5, 2.5);    // Calls double add(double, double) -> 4.0
```

### What Makes Functions Different?

Functions are distinguished by their **signature**:
- Function name
- Number of parameters
- Types of parameters

**NOT** part of signature (can't overload on these):
- Return type alone
- Parameter names

```cpp
// These are THE SAME function - won't compile together!
int getValue();
double getValue();  // Error: differs only in return type

// These are also the same:
void process(int x);
void process(int y);  // Just different param name = same function
```

---

## Pass-by-Value vs Pass-by-Reference

This is **crucial** to understand. It's different from Java!

### Pass-by-Value (Copy)

The function gets a **copy** of the argument. Changes don't affect the original.

```cpp
void tryToChange(int x) {
    x = 100;  // Only changes the local copy
}

int main() {
    int num = 5;
    tryToChange(num);
    std::cout << num;  // Still 5! The original wasn't changed.
}
```

### Pass-by-Reference (The Original)

Use `&` to pass the actual variable, not a copy.

```cpp
void actuallyChange(int& x) {  // Note the &
    x = 100;  // Changes the original!
}

int main() {
    int num = 5;
    actuallyChange(num);
    std::cout << num;  // Now 100! The original was changed.
}
```

### Visual Comparison

```
Pass-by-Value:                    Pass-by-Reference:
+-------------+                   +-------------+
|  main()     |                   |  main()     |
|  num = 5    |                   |  num = 5 ←──────┐
+-------------+                   +-------------+   │
      │ copy                            │           │
      ▼                                 ▼ reference │
+-------------+                   +-------------+   │
|  func()     |                   |  func()     |   │
|  x = 5      |  (separate)       |  x ─────────────┘
+-------------+                   +-------------+
                                  (x IS num, not a copy)
```

---

## When to Use Each

### Pass-by-Value: Small Types

For `int`, `double`, `char`, `bool`, and pointers - just copy them:

```cpp
void process(int x);        // int = 4 bytes, copy is fine
void calc(double d);        // double = 8 bytes, still fine
void check(char c);         // char = 1 byte
void toggle(bool flag);     // bool = 1 byte
```

### Pass-by-Reference (&): When You Need to Modify

```cpp
void doubleIt(int& num) {
    num *= 2;  // Modifies the caller's variable
}

void swapValues(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}
```

### Pass-by-Const-Reference (const&): Large Types, Read-Only

For `std::string`, `std::vector`, and objects - use `const&` to avoid copying:

```cpp
// BAD: Copies the entire string (could be megabytes!)
void printBad(std::string text) {
    std::cout << text;
}

// GOOD: Just passes a reference (8 bytes, always)
void printGood(const std::string& text) {
    std::cout << text;
}

// GOOD: Vector could have millions of elements
void analyze(const std::vector<int>& data) {
    // Process data without copying it
}
```

### Summary Table

| Type                      | How to Pass          | Why                           |
|---------------------------|----------------------|-------------------------------|
| `int`, `double`, `char`   | By value             | Small, copy is fast           |
| `bool`, pointers          | By value             | Small, copy is fast           |
| `std::string`             | `const&` (read)      | Could be huge                 |
| `std::vector`             | `const&` (read)      | Could be huge                 |
| Any object                | `const&` (read)      | Could be huge                 |
| Need to modify?           | `&` (no const)       | To change caller's variable   |

**Rule of thumb**: If it's bigger than ~16 bytes or you're unsure, use `const&`.

---

## Multiple Return Values

C++ functions can only return one value. To "return" multiple values, use reference parameters:

```cpp
void getMinMax(const std::vector<int>& numbers, int& min, int& max) {
    min = numbers[0];
    max = numbers[0];

    for (int n : numbers) {
        if (n < min) min = n;
        if (n > max) max = n;
    }
}

// Usage:
std::vector<int> data = {3, 7, 1, 9, 4};
int minimum, maximum;
getMinMax(data, minimum, maximum);
// minimum is now 1, maximum is now 9
```

**Note**: Modern C++ (C++17) has structured bindings and `std::tuple` for cleaner multiple returns. We'll cover those in later labs.

---

## Key Differences from Java

| Feature           | Java                             | C++                            |
|-------------------|----------------------------------|--------------------------------|
| Default params    | Not supported                    | Supported                      |
| Overloading       | Yes                              | Yes                            |
| Pass-by-reference | Only for objects (via reference) | Explicit with `&`              |
| Primitives        | Always pass-by-value             | Value or reference, you choose |
| const parameters  | `final` (less common)            | `const&` very common           |

### Java vs C++ Reference Behavior

In Java, objects are passed by reference automatically:
```java
// Java
void modify(ArrayList<Integer> list) {
    list.add(42);  // Modifies the original
}
```

In C++, you must explicitly use `&`:
```cpp
// C++
void modify(std::vector<int>& vec) {  // Note the &
    vec.push_back(42);  // Modifies the original
}

void dontModify(std::vector<int> vec) {  // No &
    vec.push_back(42);  // Only modifies the copy!
}
```

---

## Common Mistakes

### 1. Forgetting & for reference parameters

```cpp
// BUG: This doesn't swap - just swaps copies!
void swapWrong(int a, int b) {
    int temp = a;
    a = b;
    b = temp;
}

// FIX: Use references
void swapRight(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}
```

### 2. Default params in wrong order

```cpp
// BUG: Default before non-default
void func(int a = 10, int b);  // Compiler error!

// FIX: Defaults at the end
void func(int b, int a = 10);
```

### 3. Trying to overload on return type only

```cpp
// BUG: Can't distinguish by return type
int getValue();
double getValue();  // Error!

// FIX: Different parameter types or use different names
int getIntValue();
double getDoubleValue();
```

### 4. Copying large objects unnecessarily

```cpp
// BAD: Copies entire string on every call
int countWords(std::string text) { ... }

// GOOD: Just passes a reference
int countWords(const std::string& text) { ... }
```

### 5. Forgetting const for read-only references

```cpp
// BAD: Could accidentally modify the input
int getLength(std::string& text) {
    text = "oops";  // Accidentally modified!
    return text.length();
}

// GOOD: const prevents accidental modification
int getLength(const std::string& text) {
    // text = "oops";  // Compiler error! Can't modify const
    return text.length();
}
```

---

## Your Tasks

Complete the TODO functions in [Lab.cpp](Lab.cpp):

1. **TODO 1**: `square(n)` - Return n squared
2. **TODO 2**: `calculateArea(width, height)` - Return rectangle area
3. **TODO 3**: `greet(name)` - Use default parameter "World"
4. **TODO 4**: `add(a, b)` - Add two ints (overload 1)
5. **TODO 5**: `add(a, b, c)` - Add three ints (overload 2)
6. **TODO 6**: `add(a, b)` - Add two doubles (overload 3)
7. **TODO 7**: `doubleValue(num)` - Double using pass-by-reference
8. **TODO 8**: `swapValues(x, y)` - Swap using pass-by-reference
9. **TODO 9**: `getLength(text)` - Use const reference for string
10. **TODO 10**: `getMinMax(numbers, min, max)` - Multiple "returns" via reference

---

## Compilation & Testing

### Compile and run your code

```bash
cd c:\Users\ofiel\code\cplusplus\Lab04_Functions

# Compile your lab
g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram

# Run to see your output
./myprogram.exe
```

### Run the tests

```bash
# Compile tests (includes Lab.cpp automatically)
g++ -std=c++17 -Wall -Wextra TestRunner.cpp -o test

# Run tests
./test.exe
```

---

## Going Deeper

### Function Declarations vs Definitions

You can **declare** a function before **defining** it:

```cpp
// Declaration (prototype) - tells compiler "this exists"
int square(int n);

int main() {
    int x = square(5);  // OK - compiler knows about square
}

// Definition (implementation) - the actual code
int square(int n) {
    return n * n;
}
```

This is important for organizing larger programs with header files (covered in Lab 36).

### Inline Functions

For tiny functions, you can suggest the compiler inline them:

```cpp
inline int square(int n) {
    return n * n;
}
```

The compiler may replace calls with the actual code (faster, but larger binary).

### constexpr Functions (C++11)

Functions that can be evaluated at compile time:

```cpp
constexpr int square(int n) {
    return n * n;
}

int arr[square(5)];  // Array of 25 elements - computed at compile time!
```

### Auto Return Type (C++14)

Let the compiler figure out the return type:

```cpp
auto add(int a, int b) {
    return a + b;  // Compiler deduces: returns int
}
```

---

## Key Takeaways

1. **Default parameters** go at the END of the parameter list
2. **Overloading** = same name, different parameters
3. **Pass-by-value** copies; **pass-by-reference** (&) modifies original
4. **const&** = efficient AND safe (can't modify)
5. Use `const&` for strings, vectors, and objects
6. Use value for small types (int, double, char, bool)
7. References let you "return" multiple values

---

## What's Next?

Once you've completed this lab:

1. Read Chapter 7.2-7.4 (Arrays) in Stroustrup's book
2. Move on to **Lab 5: Arrays & Strings**

Great job learning C++ functions!
