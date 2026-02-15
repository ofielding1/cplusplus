# Lab 2: Variables & Types

Welcome to Lab 2! Now that you can print "Hello World", let's explore C++'s type system and how it differs from Java.

## What You'll Learn
- Primitive data types (`int`, `double`, `char`, `bool`)
- The `sizeof` operator
- Type sizes and platform differences
- `const` keyword for immutability
- `auto` keyword for type inference
- Integer overflow behavior
- Type casting (C-style vs C++ style)

## Book Reading
**Before starting**:
- **Chapter 2.2**: Type, Variables, and Arithmetic (pp. 23-28)
- **Chapter 6.2**: Types (pp. 133-143) - Overview of C++ type system

**Focus on**: Built-in types, `auto`, `const`, type sizes, overflow behavior

**After completing**: Read Chapter 6 more thoroughly for deep understanding of the type system

---

## C++ Type System

### Primitive Types

C++ has built-in primitive types that map directly to hardware:

```cpp
// Integer types
int age = 25;              // Whole numbers (typically 4 bytes)
short small = 100;         // Smaller integer (typically 2 bytes)
long big = 1000000;        // Larger integer (4 or 8 bytes)
long long huge = 9999999999LL;  // Very large (at least 8 bytes)

// Floating-point types
float temp = 98.6f;        // Single precision (4 bytes)
double price = 19.99;      // Double precision (8 bytes) - preferred!

// Character type
char letter = 'A';         // Single character (1 byte)
char grade = 65;           // Also valid! (65 is ASCII for 'A')

// Boolean type
bool isTrue = true;        // true or false (usually 1 byte)
bool isFalse = false;
```

### Key Differences from Java

| Feature | Java | C++ |
|---------|------|-----|
| Type sizes | Fixed (int always 4 bytes) | Platform-dependent (int usually 4) |
| Overflow | Wraps silently | Wraps silently (undefined for signed) |
| char type | 16-bit Unicode | 8-bit ASCII (typically) |
| boolean | `boolean` keyword | `bool` keyword |
| Strings | Reference type (object) | `std::string` class or C-string |

---

## The `sizeof` Operator

C++ provides `sizeof` to check how many bytes a type uses:

```cpp
#include <iostream>

int main() {
    std::cout << "Size of int: " << sizeof(int) << " bytes" << std::endl;
    std::cout << "Size of double: " << sizeof(double) << " bytes" << std::endl;
    std::cout << "Size of char: " << sizeof(char) << " bytes" << std::endl;
    std::cout << "Size of bool: " << sizeof(bool) << " bytes" << std::endl;

    int x = 42;
    std::cout << "Size of x: " << sizeof(x) << " bytes" << std::endl;

    return 0;
}
```

**Typical output** (on 64-bit systems):
```
Size of int: 4 bytes
Size of double: 8 bytes
Size of char: 1 byte
Size of bool: 1 byte
Size of x: 4 bytes
```

**Why this matters**:
- Memory efficiency - know how much space your variables use
- Platform portability - sizes can vary
- Understanding data layout for low-level programming

**Guaranteed sizes**:
- `char` is always 1 byte
- `sizeof(char) <= sizeof(short) <= sizeof(int) <= sizeof(long) <= sizeof(long long)`

---

## The `const` Keyword

`const` makes variables immutable (cannot be changed after initialization):

```cpp
const double PI = 3.14159;
const int MAX_SCORE = 100;

// This would cause a compile error:
// PI = 3.14;  // ERROR: assignment of read-only variable 'PI'
```

### const vs Java final

**Similarities**:
- Both prevent reassignment
- Both must be initialized when declared

**Differences**:
- C++ `const` is more powerful (can apply to pointers, references, member functions)
- C++ enforces `const` more strictly
- C++ has `const` correctness (we'll learn more in Lab 10)

**When to use const**:
- Mathematical constants (`PI`, `E`)
- Configuration values (`MAX_USERS`, `TIMEOUT`)
- Anything that shouldn't change
- **Best practice**: Use `const` whenever possible!

```cpp
const int DAYS_IN_WEEK = 7;
const std::string APP_NAME = "MyApp";
const double TAX_RATE = 0.08;
```

---

## Type Inference with `auto`

C++11 introduced `auto` for automatic type deduction:

```cpp
auto number = 42;           // Compiler deduces: int
auto decimal = 3.14;        // Compiler deduces: double
auto letter = 'X';          // Compiler deduces: char
auto text = "Hello";        // Compiler deduces: const char*
auto name = std::string("Alice");  // Compiler deduces: std::string
```

### Benefits of `auto`
1. **Less typing** for complex types
2. **Prevents type mismatches**
3. **Easier refactoring**

```cpp
// Without auto
std::vector<std::string>::iterator it = names.begin();

// With auto
auto it = names.begin();  // Much cleaner!
```

### When to use `auto`
- ✅ Iterator types
- ✅ Complex template types
- ✅ Lambda expressions (later labs)
- ✅ When type is obvious from context

### When NOT to use `auto`
- ❌ When it makes code less readable
- ❌ When you need a specific type (narrowing conversions)

```cpp
// Bad - unclear what type this is
auto x = someFunction();

// Good - type is clear
int userCount = getUserCount();
```

---

## Integer Overflow

C++ doesn't check for overflow - numbers wrap around!

```cpp
char small = 127;     // Maximum value for signed char
small = small + 1;    // Overflows!
std::cout << (int)small << std::endl;  // Prints: -128

unsigned char usmall = 255;  // Maximum for unsigned char
usmall = usmall + 1;         // Wraps to 0
std::cout << (int)usmall << std::endl;  // Prints: 0
```

### Why This Happens

**Signed char** (8 bits):
- Range: -128 to 127
- Binary representation uses two's complement
- 127 + 1 = 10000000 in binary = -128

**Unsigned char** (8 bits):
- Range: 0 to 255
- 255 + 1 wraps to 0

### Key Differences from Java

**Java**:
- Has `BigInteger` for arbitrary precision
- Overflow still wraps, but you can use larger types
- `int` is always 32-bit

**C++**:
- No built-in arbitrary precision
- Overflow for *signed* integers is *undefined behavior* (dangerous!)
- Overflow for *unsigned* integers is well-defined (wraps)
- Choose the right size for your data

**Best practices**:
- Use `int` for most integers
- Use `long long` for very large numbers
- Use `unsigned` only when you need it (bit operations, array indices)
- Be aware of overflow - validate inputs!

---

## Type Casting

C++ has multiple ways to convert between types:

### 1. C-Style Cast (Old, avoid in modern C++)
```cpp
double precise = 9.99;
int rounded = (int)precise;  // Truncates to 9
```

### 2. static_cast (Preferred in C++)
```cpp
double precise = 9.99;
int rounded = static_cast<int>(precise);  // Truncates to 9
```

### Why use static_cast?
- ✅ More explicit and searchable
- ✅ Compiler checks validity
- ✅ Safer than C-style casts
- ✅ Compile-time checking

### Other C++ Casts (for later)
- `dynamic_cast` - For polymorphic types (Lab 17)
- `const_cast` - Remove const (rarely needed)
- `reinterpret_cast` - Dangerous low-level cast (avoid!)

### Implicit Conversions
C++ can automatically convert some types:

```cpp
int x = 42;
double y = x;  // OK: int → double (widening, no data loss)

double a = 9.99;
int b = a;     // Warning: double → int (narrowing, loses precision)
```

**Best practice**: Use explicit casts for narrowing conversions to show intent.

---

## Syntax & Examples

### Complete Example

```cpp
#include <iostream>
#include <string>

int main() {
    // Basic types
    int age = 25;
    double salary = 75000.50;
    char grade = 'A';
    bool employed = true;

    std::cout << "Age: " << age << std::endl;
    std::cout << "Salary: $" << salary << std::endl;
    std::cout << "Grade: " << grade << std::endl;
    std::cout << "Employed: " << employed << std::endl;  // Prints 1 or 0

    // sizeof
    std::cout << "\nType sizes:" << std::endl;
    std::cout << "int: " << sizeof(int) << " bytes" << std::endl;
    std::cout << "double: " << sizeof(double) << " bytes" << std::endl;

    // const
    const double PI = 3.14159;
    std::cout << "\nPI: " << PI << std::endl;

    // auto
    auto number = 100;
    auto price = 19.99;
    std::cout << "\nAuto number: " << number << std::endl;
    std::cout << "Auto price: $" << price << std::endl;

    // Type casting
    double exact = 7.89;
    int truncated = static_cast<int>(exact);
    std::cout << "\nExact: " << exact << std::endl;
    std::cout << "Truncated: " << truncated << std::endl;

    return 0;
}
```

---

## Common Mistakes

### 1. Integer Division
```cpp
int a = 5;
int b = 2;
double result = a / b;  // Result is 2.0, NOT 2.5!

// Fix: Cast to double first
double correct = static_cast<double>(a) / b;  // Now 2.5
```

### 2. Forgetting to Initialize
```cpp
int x;  // Uninitialized! Contains garbage value
std::cout << x;  // Undefined behavior!

// Always initialize:
int y = 0;  // OK
int z{0};   // C++11 style (preferred)
```

### 3. char vs int confusion
```cpp
char digit = '5';           // Character '5', ASCII value 53
int number = 5;             // Integer 5

std::cout << digit << std::endl;    // Prints: 5
std::cout << (int)digit << std::endl;  // Prints: 53 (ASCII value)
```

### 4. Unsigned subtraction
```cpp
unsigned int x = 5;
unsigned int y = 10;
unsigned int result = x - y;  // Wraps around! Very large number

// If you need negative results, use signed int
```

### 5. Float precision
```cpp
float f = 0.1f;
f = f + 0.1f;
f = f + 0.1f;
std::cout << (f == 0.3f);  // Might print 0 (false)!

// Use double for better precision, or avoid == with floats
```

---

## Your Tasks

Complete the TODOs in [Lab.cpp](Lab.cpp):

1. **TODO 1**: Create variables of different types and print them
2. **TODO 2**: Use `sizeof` to check type sizes
3. **TODO 3**: Create `const` variables
4. **TODO 4**: Use `auto` for type inference
5. **TODO 5**: Demonstrate integer overflow
6. **TODO 6**: Practice type casting

All TODO instructions are placed directly in the code where you'll write your solution!

---

## Compilation & Testing

### Compile and run your code

```bash
cd c:\Users\ofiel\code\cplusplus\Lab02_Variables

# Compile
g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram

# Run
./myprogram.exe
```

### Run the tests

```bash
g++ -std=c++17 -Wall -Wextra Lab.cpp TestRunner.cpp -o test
./test.exe
```

---

## Going Deeper

### Numeric Limits

C++ provides `<limits>` header to check type limits:

```cpp
#include <iostream>
#include <limits>

int main() {
    std::cout << "int min: " << std::numeric_limits<int>::min() << std::endl;
    std::cout << "int max: " << std::numeric_limits<int>::max() << std::endl;
    std::cout << "double min: " << std::numeric_limits<double>::min() << std::endl;
    std::cout << "double max: " << std::numeric_limits<double>::max() << std::endl;
    return 0;
}
```

### Fixed-Width Integer Types (C++11)

For guaranteed sizes, use types from `<cstdint>`:

```cpp
#include <cstdint>

int8_t   tiny = 127;      // Exactly 8 bits
int16_t  small = 32767;   // Exactly 16 bits
int32_t  medium = 2147483647;  // Exactly 32 bits
int64_t  large = 9223372036854775807LL;  // Exactly 64 bits

uint8_t  utiny = 255;     // Unsigned 8 bits
uint32_t umedium = 4294967295U;  // Unsigned 32 bits
```

**When to use**:
- Serialization (saving/loading data)
- Network protocols
- Hardware interfaces
- When exact size matters

### Brace Initialization (C++11)

Safer initialization that prevents narrowing:

```cpp
int x{42};        // OK
int y{3.14};      // ERROR: narrowing conversion
double z{3.14};   // OK

int a = 3.14;     // Warning, but compiles
```

**Benefits**:
- Prevents narrowing conversions
- Works with all types
- Consistent syntax

### Type Aliases

Create custom type names with `using`:

```cpp
using Distance = double;
using StudentID = int;

Distance miles = 100.5;
StudentID id = 12345;
```

Clearer than `typedef` from C!

---

## Key Takeaways

1. **Type sizes vary** by platform - use `sizeof` to check
2. **`const` is your friend** - use it for immutable values
3. **`auto` reduces typing** - but don't sacrifice readability
4. **Overflow is silent** - be careful with arithmetic
5. **Use `static_cast`** for explicit conversions
6. **Initialize variables** - uninitialized = undefined behavior
7. **C++ is closer to hardware** than Java - you control more, but with more responsibility

---

## What's Next?

Once you've completed this lab:

1. Read Chapter 9 (Statements) in Stroustrup's book
2. Move on to **Lab 3: Control Flow & Loops**

Great job learning C++ types! 🎉
