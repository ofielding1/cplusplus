# Lab 5: Arrays & Strings

Welcome to Lab 5 - the final lab of Phase 1! You'll learn about C-style arrays, modern std::array, C-strings, and std::string.

## What You'll Learn
- C-style arrays (fixed size, decay to pointers)
- std::array (modern, safer fixed-size array)
- C-strings (null-terminated char arrays)
- std::string (modern, flexible string class)
- Converting between array/string types
- Common string operations

## Book Reading
**Before starting**:
- **Chapter 7.2**: Arrays (pp. 174-178)
- **Chapter 7.3**: Pointers and Arrays (pp. 178-185)
- **Chapter 7.4**: Pointers and const (pp. 185-188)

**Focus on**: Array decay, pointer arithmetic basics, string literals

---

## C-Style Arrays

### Declaration and Initialization

```cpp
// Declare and initialize
int numbers[5] = {1, 2, 3, 4, 5};

// Size inferred from initializer
int values[] = {10, 20, 30};  // Size is 3

// Declare with size, default values (0 for int)
int zeros[10] = {};  // All zeros

// Access elements (0-indexed, like Java)
numbers[0] = 100;    // First element
int last = numbers[4];  // Last element
```

### Array Decay (IMPORTANT!)

When you pass a C-style array to a function, it "decays" to a pointer:

```cpp
void process(int arr[]) {
    // arr is actually a pointer (int*)
    // You CANNOT get the size from arr!
}

void process(int* arr) {  // Same thing!
}

// You MUST pass size separately:
void process(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        std::cout << arr[i] << " ";
    }
}
```

### Getting Array Size (Only Works Locally!)

```cpp
int numbers[] = {1, 2, 3, 4, 5};

// Works here (before decay):
int size = sizeof(numbers) / sizeof(numbers[0]);  // 5

// But inside a function that receives int[], this doesn't work!
```

---

## std::array (Modern C++)

`std::array` is a safer, modern alternative to C-style arrays:

```cpp
#include <array>

// Declaration (size is part of the type!)
std::array<int, 5> numbers = {1, 2, 3, 4, 5};

// Access elements
numbers[0] = 100;
int first = numbers.front();
int last = numbers.back();

// Get size (works everywhere!)
int size = numbers.size();  // 5

// Iterate
for (int n : numbers) {
    std::cout << n << " ";
}
```

### Comparison: C-style vs std::array

| Feature           | C-style `int arr[5]`    | `std::array<int, 5>`   |
|-------------------|-------------------------|------------------------|
| Size known?       | Only locally            | Always (.size())       |
| Bounds checking   | No                      | Yes (.at())            |
| Pass to function  | Decays to pointer       | Stays as array         |
| Copy              | Can't copy directly     | Can copy with =        |
| Iterators         | Pointers only           | Full iterator support  |

**Recommendation**: Use `std::array` for fixed-size arrays, `std::vector` for dynamic arrays.

---

## C-Strings (Null-Terminated)

C-strings are char arrays ending with `'\0'` (null character):

```cpp
// String literal (automatically null-terminated)
const char* greeting = "Hello";  // {'H','e','l','l','o','\0'}

// Char array
char name[] = "World";  // Size is 6 (includes '\0')

// Manual creation
char manual[6] = {'H', 'e', 'l', 'l', 'o', '\0'};
```

### Working with C-Strings

```cpp
#include <cstring>  // C string functions

const char* str = "Hello";

// Length (NOT including null terminator)
int len = strlen(str);  // 5

// Copy
char dest[10];
strcpy(dest, str);

// Compare
if (strcmp(str, "Hello") == 0) {
    // Strings are equal
}

// Concatenate
char buffer[20] = "Hello ";
strcat(buffer, "World");  // "Hello World"
```

### Iterating C-Strings

```cpp
const char* str = "Hello";

// Method 1: Using index
for (int i = 0; str[i] != '\0'; i++) {
    std::cout << str[i];
}

// Method 2: Using pointer
for (const char* p = str; *p != '\0'; p++) {
    std::cout << *p;
}
```

---

## std::string (Modern C++)

`std::string` is the preferred way to work with strings in C++:

```cpp
#include <string>

// Creation
std::string greeting = "Hello";
std::string name("World");
std::string empty;  // ""

// Concatenation (easy!)
std::string message = greeting + " " + name;  // "Hello World"
greeting += "!";  // "Hello!"

// Length
int len = greeting.length();  // or .size()

// Access characters
char first = greeting[0];      // 'H'
char safe = greeting.at(0);    // 'H' (with bounds checking)
```

### Useful std::string Methods

```cpp
std::string str = "Hello World";

// Substring
std::string sub = str.substr(0, 5);    // "Hello"
std::string sub2 = str.substr(6);      // "World" (to end)

// Find
size_t pos = str.find("World");        // 6
size_t nope = str.find("xyz");         // std::string::npos

// Check if found
if (str.find("World") != std::string::npos) {
    std::cout << "Found it!";
}

// Replace
str.replace(6, 5, "C++");              // "Hello C++"

// Insert
str.insert(5, " there");               // "Hello there C++"

// Erase
str.erase(5, 6);                       // "Hello C++"

// Clear
str.clear();                           // ""

// Empty check
if (str.empty()) { }
```

### String Comparison

```cpp
std::string a = "Hello";
std::string b = "Hello";
std::string c = "World";

// Use == (unlike Java!)
if (a == b) {
    std::cout << "Equal!";
}

// Lexicographic comparison
if (a < c) {
    std::cout << "Hello comes before World";
}
```

---

## Key Differences from Java

| Feature                   | Java                    | C++                               |
|---------------------------|-------------------------|-----------------------------------|
| String type               | `String` (immutable)    | `std::string` (mutable)           |
| String comparison         | `.equals()`             | `==` works directly!              |
| String concatenation      | `+` or `StringBuilder`  | `+` or `+=`                       |
| Array size                | `.length`               | C-array: manual, std::array: `.size()` |
| Array bounds check        | Always (throws)         | Only with `.at()`                 |
| Null-terminated strings   | Not exposed             | C-strings use `'\0'`              |
| String literals           | Immutable String        | `const char*` or convert to `std::string` |

### Converting Between Types

```cpp
// C-string to std::string
const char* cstr = "Hello";
std::string str = cstr;  // Automatic conversion

// std::string to C-string
std::string str = "Hello";
const char* cstr = str.c_str();  // Returns pointer

// C-array to std::vector
int arr[] = {1, 2, 3};
std::vector<int> vec(arr, arr + 3);

// Or manually:
std::vector<int> vec;
for (int i = 0; i < 3; i++) {
    vec.push_back(arr[i]);
}
```

---

## Common Mistakes

### 1. Forgetting to pass array size

```cpp
// BUG: Can't get size from decayed pointer
void sum(int arr[]) {
    int size = sizeof(arr) / sizeof(arr[0]);  // WRONG!
}

// FIX: Always pass size separately
void sum(int arr[], int size) {
    // Now you know the size
}
```

### 2. Modifying string literals

```cpp
// BUG: String literals are read-only!
char* str = "Hello";
str[0] = 'J';  // CRASH or undefined behavior!

// FIX: Use a char array if you need to modify
char str[] = "Hello";
str[0] = 'J';  // OK: "Jello"
```

### 3. Buffer overflow with C-strings

```cpp
// BUG: Destination too small!
char dest[5];
strcpy(dest, "Hello World");  // Overflow!

// FIX: Ensure buffer is large enough
char dest[20];
strcpy(dest, "Hello World");  // OK
```

### 4. Comparing C-strings with ==

```cpp
const char* a = "Hello";
const char* b = "Hello";

// BUG: Compares pointers, not content!
if (a == b) { }  // Might be false!

// FIX: Use strcmp
if (strcmp(a, b) == 0) { }

// Or convert to std::string
if (std::string(a) == std::string(b)) { }
```

### 5. Forgetting null terminator

```cpp
// BUG: Not null-terminated!
char str[5] = {'H', 'e', 'l', 'l', 'o'};
std::cout << str;  // Prints garbage after "Hello"

// FIX: Include null terminator
char str[6] = {'H', 'e', 'l', 'l', 'o', '\0'};
```

---

## Your Tasks

Complete the TODO functions in [Lab.cpp](Lab.cpp):

1. **TODO 1**: `sumArray(arr, size)` - Sum a C-style array
2. **TODO 2**: `getFirst(arr)` - Get first element of std::array
3. **TODO 3**: `countChar(str, target)` - Count char in C-string
4. **TODO 4**: `getStringLength(str)` - Get std::string length
5. **TODO 5**: `concatenate(a, b)` - Join two strings with space
6. **TODO 6**: `getSubstring(str, start, len)` - Extract substring
7. **TODO 7**: `findPosition(str, target)` - Find substring position
8. **TODO 8**: `replaceFirst(str, from, to)` - Replace first occurrence
9. **TODO 9**: `toUpperCase(str)` - Convert string to uppercase
10. **TODO 10**: `arrayToVector(arr, size)` - Convert array to vector

---

## Compilation & Testing

### Compile and run your code

```bash
cd c:\Users\ofiel\code\cplusplus\Lab05_ArraysStrings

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

### std::string_view (C++17)

A non-owning view of a string (no copying!):

```cpp
#include <string_view>

void print(std::string_view sv) {
    std::cout << sv;  // No copy made!
}

print("Hello");           // Works with literals
print(std::string("Hi")); // Works with std::string
```

### Raw String Literals (C++11)

For strings with special characters:

```cpp
// Regular string (need escapes)
std::string path = "C:\\Users\\Name\\file.txt";
std::string json = "{\"key\": \"value\"}";

// Raw string literal (no escapes!)
std::string path = R"(C:\Users\Name\file.txt)";
std::string json = R"({"key": "value"})";

// Multi-line raw string
std::string multi = R"(
    Line 1
    Line 2
    Line 3
)";
```

### std::span (C++20)

A view over contiguous data (like arrays):

```cpp
#include <span>

void process(std::span<int> data) {
    for (int n : data) {
        std::cout << n << " ";
    }
}

int arr[] = {1, 2, 3, 4, 5};
process(arr);  // Works!

std::vector<int> vec = {1, 2, 3};
process(vec);  // Works!
```

---

## Key Takeaways

1. **C-style arrays decay to pointers** - always pass size separately
2. **Use std::array** for fixed-size arrays (safer, knows its size)
3. **Use std::vector** for dynamic arrays (covered in Phase 4)
4. **C-strings end with '\0'** - the null terminator
5. **Use std::string** for string manipulation (mutable, easy to use)
6. **String comparison with ==** works in C++ (unlike Java's .equals())
7. **Pass strings by const&** to avoid copying

---

## What's Next?

Congratulations on completing Phase 1!

Next up: **Project 1** - A mini-project to reinforce everything you've learned!

After that, **Phase 2: Memory & Pointers** - the biggest difference from Java!
