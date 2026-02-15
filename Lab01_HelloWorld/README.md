# Lab 1: HelloWorld & Compilation

Welcome to your first C++ lab! This lab introduces you to basic C++ syntax and the compilation process.

## What You'll Learn
- How to write a simple C++ program
- The `#include` directive and headers
- Using `std::cout` for output
- The difference between C++ and Java compilation
- How the C++ compilation process works

## Book Reading
**Before starting**: Skim these chapters to get familiar with C++
- **Chapter 1**: Notes to the Reader (pp. 3-16)
- **Chapter 2**: A Tour of C++: The Basics - sections 2.1-2.3 (pp. 17-28)

**Focus on**: Basic syntax, compilation model, how to write Hello World

**After completing**: Read these chapters thoroughly to deepen your understanding

---

## C++ Syntax Basics

### The Simplest C++ Program

```cpp
#include <iostream>

int main() {
    std::cout << "Hello, World!" << std::endl;
    return 0;
}
```

Let's break this down line by line:

### 1. `#include <iostream>`

```cpp
#include <iostream>
```

- This is a **preprocessor directive** (starts with `#`)
- It tells the compiler to include the iostream **header file**
- `iostream` = Input/Output Stream (gives us `std::cout`)
- Similar to Java's `import`, but works differently (we'll see how below)

### 2. `int main()`

```cpp
int main() {
    // Your code here
    return 0;
}
```

- **Every C++ program** must have a `main()` function
- This is where program execution begins
- `int` means it returns an integer (0 = success, non-zero = error)
- No `public static void main(String[] args)` wrapper class needed!

### 3. `std::cout`

```cpp
std::cout << "Hello!" << std::endl;
```

- `std::cout` = **C**haracter **OUT**put stream (console output)
- `std::` = namespace (like Java packages)
- `<<` = insertion operator (puts data into the stream)
- `std::endl` = end line + flush buffer (similar to `\n` but safer)

You can chain multiple `<<` operators:

```cpp
std::cout << "Hello " << "World " << 42 << std::endl;
// Output: Hello World 42
```

### 4. `return 0;`

```cpp
return 0;
```

- Returns 0 to the operating system
- 0 means "program succeeded"
- Any other number means an error occurred

---

## Key Differences from Java

### Compilation Model

**Java**:
```
.java file → javac compiler → .class bytecode → JVM interprets → runs
```

**C++**:
```
.cpp file → g++ compiler → machine code executable → runs directly
```

Key differences:
1. **No Virtual Machine**: C++ compiles directly to machine code for your CPU
2. **Faster execution**: No interpretation overhead
3. **Platform-specific**: Binary works only on the OS/architecture it was compiled for
4. **Compilation steps**: Preprocessing → Compilation → Linking

### No Classes Required

**Java** (must wrap in class):
```java
public class HelloWorld {
    public static void main(String[] args) {
        System.out.println("Hello!");
    }
}
```

**C++** (standalone function):
```cpp
#include <iostream>

int main() {
    std::cout << "Hello!" << std::endl;
    return 0;
}
```

### Headers vs Imports

**Java**:
```java
import java.util.ArrayList;  // Import a class
```

**C++**:
```cpp
#include <iostream>    // Include header file
#include <string>      // Another header
```

- Java `import` tells compiler where to find classes
- C++ `#include` literally copies the header file content into your code
- C++ headers declare what's available, not implement it

---

## Understanding Compilation

### The Three Stages

When you compile a C++ program, three things happen:

#### 1. **Preprocessing** (handles `#` directives)
```
#include <iostream>  →  [Copies iostream content into your file]
#define MAX 100      →  [Replaces all MAX with 100]
```

The preprocessor:
- Includes header files (`#include`)
- Processes macros (`#define`)
- Handles conditional compilation (`#ifdef`)

#### 2. **Compilation** (creates object files)
```
Lab.cpp  →  Lab.o  (machine code, but not yet executable)
```

The compiler:
- Checks syntax
- Generates machine code
- Creates `.o` or `.obj` files (object files)

#### 3. **Linking** (combines everything)
```
Lab.o + iostream code + other libraries  →  test.exe
```

The linker:
- Combines your code with library code
- Resolves function calls
- Creates the final executable

### Why This Matters

In Java, you don't think about linking. In C++:
- Compilation errors = syntax problems in your code
- **Linker errors** = missing function definitions, library problems

---

## Namespaces

### What is `std::`?

```cpp
std::cout   // cout from the std namespace
std::string // string from the std namespace
std::endl   // endl from the std namespace
```

- `std` is the **standard namespace**
- Contains all C++ standard library features
- Prevents name conflicts

### Why Not Just `cout`?

You *can* write this:

```cpp
using namespace std;  // Import everything from std

int main() {
    cout << "Hello!" << endl;  // No std:: needed
    return 0;
}
```

**But don't!** Here's why:

```cpp
using namespace std;

int cout = 5;  // Oops! Conflicts with std::cout
```

**Best practice**: Always use `std::` prefix

---

## Syntax & Examples

### Printing Different Types

```cpp
#include <iostream>
#include <string>

int main() {
    // Printing strings
    std::cout << "Hello, World!" << std::endl;

    // Printing numbers
    std::cout << 42 << std::endl;
    std::cout << 3.14159 << std::endl;

    // Printing variables
    int age = 25;
    std::cout << age << std::endl;

    // Combining text and variables
    std::string name = "Alice";
    std::cout << "My name is " << name << std::endl;

    // Chaining multiple values
    std::cout << "I am " << age << " years old" << std::endl;

    return 0;
}
```

### Creating Variables

```cpp
// Integers
int age = 25;
int year = 2025;

// Decimal numbers
double pi = 3.14159;
float temperature = 98.6f;  // f suffix for float

// Strings (need #include <string>)
std::string name = "Alice";
std::string greeting = "Hello!";

// Characters (single quotes!)
char grade = 'A';
char initial = 'B';

// Booleans
bool isStudent = true;
bool isRaining = false;
```

---

## Common Mistakes

### 1. Forgetting `#include <iostream>`

**Error**:
```cpp
int main() {
    std::cout << "Hello!";  // ERROR: std::cout not found
}
```

**Fix**: Add `#include <iostream>` at the top

### 2. Forgetting `#include <string>`

**Error**:
```cpp
#include <iostream>

int main() {
    std::string name = "Bob";  // ERROR: std::string not found
}
```

**Fix**: Add `#include <string>`

### 3. Forgetting `std::` prefix

**Error**:
```cpp
#include <iostream>

int main() {
    cout << "Hello!";  // ERROR: cout not found
}
```

**Fix**: Use `std::cout`

### 4. Using double quotes for characters

**Error**:
```cpp
char grade = "A";  // ERROR: "A" is a string, not a character
```

**Fix**: Use single quotes: `char grade = 'A';`

### 5. Forgetting semicolons

**Error**:
```cpp
std::cout << "Hello"  // ERROR: missing semicolon
```

**Fix**: Every statement needs a semicolon: `std::cout << "Hello";`

### 6. Forgetting `return 0;`

Not always an error, but good practice:
```cpp
int main() {
    std::cout << "Hello!";
    return 0;  // Always include this!
}
```

---

## Your Tasks

Complete the TODOs in [Lab.cpp](Lab.cpp):

1. **TODO 1**: Print "Hello, C++!" to the console
2. **TODO 2**: Print "Welcome to Lab 1" on a new line
3. **TODO 3**: Create a string variable with your name and print it
4. **TODO 4**: Create an int variable with value 2025 and print it
5. **TODO 5**: Print "I am learning C++ in 2025!" using variables

All TODO instructions are placed directly in the code where you'll write your solution!

---

## Compilation & Testing

### Step 1: Navigate to the lab directory

```bash
cd c:\Users\ofiel\code\cplusplus\Lab01_HelloWorld
```

### Step 2: Compile your code

```bash
g++ -std=c++17 -Wall -Wextra Lab.cpp TestRunner.cpp -o test
```

**What these flags mean**:
- `g++` - The GNU C++ compiler
- `-std=c++17` - Use C++17 standard
- `-Wall` - Enable all warnings
- `-Wextra` - Enable extra warnings
- `Lab.cpp TestRunner.cpp` - Files to compile
- `-o test` - Output executable named "test"

### Step 3: Run the tests

```bash
./test.exe
```

Or just run your program:

```bash
g++ -std=c++17 Lab.cpp -o myprogram
./myprogram.exe
```

### Expected Output

You should see:
- ✓ PASS messages in GREEN
- Your program output
- Summary of passed/failed tests

---

## Going Deeper

### Header Guards

Ever wondered why header files don't have infinite recursion? Header guards!

```cpp
// iostream.h (simplified)
#ifndef IOSTREAM_H   // If not defined
#define IOSTREAM_H   // Define it

// ... iostream code ...

#endif  // End if
```

This prevents the same header from being included multiple times.

### Compilation Flags

**Common g++ flags**:
- `-std=c++17` - Use C++17 features
- `-O2` - Optimize for speed
- `-O0` - No optimization (better for debugging)
- `-g` - Include debugging symbols
- `-Wall -Wextra -Werror` - Strict warnings
- `-o filename` - Specify output name

**Example**:
```bash
g++ -std=c++17 -O2 -Wall -Wextra Lab.cpp -o fast_program
```

### Object Files

You can compile and link separately:

```bash
# Compile to object file (don't link yet)
g++ -c Lab.cpp -o Lab.o

# Link object file to create executable
g++ Lab.o -o test
```

Useful for large projects - only recompile changed files!

### Why `endl` vs `\n`?

```cpp
std::cout << "Hello\n";     // Just newline
std::cout << "Hello" << std::endl;  // Newline + flush
```

- `\n` = newline character
- `std::endl` = newline + flush buffer
- Flushing ensures output appears immediately
- `\n` is faster but output might be delayed

**When to use which**:
- `std::endl` - When you need output now (debugging, user prompts)
- `\n` - When performance matters (lots of output)

---

## Key Takeaways

1. C++ programs start with `int main()`
2. Use `#include` to access standard library features
3. `std::cout << ... << std::endl;` prints to console
4. C++ compiles to machine code (no JVM)
5. Always use `std::` prefix (don't use `using namespace std;`)
6. Compilation has 3 steps: preprocessing → compiling → linking

---

## What's Next?

Once you've completed this lab:

1. Read Chapter 2.2 (Types, Variables, and Arithmetic) in Stroustrup's book
2. Move on to **Lab 2: Variables & Types**

Great work on your first C++ program!
