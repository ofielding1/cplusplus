# Lab 3: Control Flow & Loops

Welcome to Lab 3! Now that you understand variables and types, let's learn how to control program flow in C++.

## What You'll Learn
- `if`, `else if`, `else` statements
- Comparison and logical operators
- `switch` statements
- `for` loops (basic and range-based)
- `while` and `do-while` loops
- `break` and `continue` keywords
- Scope and lifetime of variables in loops

## Book Reading
**Before starting**:
- **Chapter 2.3**: Scope and Lifetime (pp. 28-29)
- **Chapter 9.4**: Selection Statements - if and switch (pp. 229-234)
- **Chapter 9.5**: Iteration Statements - for, while, do (pp. 234-238)

**Focus on**: How C++ handles scope in loops, switch fall-through behavior

**After completing**: Read Chapter 9 more thoroughly for advanced control flow patterns

---

## Conditional Statements

### if/else

The syntax is identical to Java:

```cpp
int score = 85;

if (score >= 90) {
    std::cout << "Grade: A" << std::endl;
} else if (score >= 80) {
    std::cout << "Grade: B" << std::endl;
} else if (score >= 70) {
    std::cout << "Grade: C" << std::endl;
} else {
    std::cout << "Grade: F" << std::endl;
}
```

### Comparison Operators

Same as Java:

| Operator | Meaning              |
|----------|----------------------|
| `==`     | Equal to             |
| `!=`     | Not equal to         |
| `<`      | Less than            |
| `>`      | Greater than         |
| `<=`     | Less than or equal   |
| `>=`     | Greater than or equal|

### Logical Operators

Same as Java:

| Operator | Meaning | Example                  |
|----------|---------|--------------------------|
| `&&`     | AND     | `a && b` (both true)     |
| `\|\|`   | OR      | `a \|\| b` (either true) |
| `!`      | NOT     | `!a` (opposite)          |

```cpp
int age = 25;
int salary = 50000;

// AND - both conditions must be true
if (age >= 18 && salary >= 30000) {
    std::cout << "Loan approved" << std::endl;
}

// OR - at least one condition must be true
if (age < 18 || salary < 20000) {
    std::cout << "High risk" << std::endl;
}

// NOT - inverts the condition
bool isMinor = !(age >= 18);
```

### C++17: if with initializer

C++17 added a nice feature - declare variables in the if statement:

```cpp
// C++17 style
if (int result = calculate(); result > 0) {
    std::cout << "Positive: " << result << std::endl;
}
// 'result' doesn't exist here - limited scope!

// Before C++17
int result = calculate();
if (result > 0) {
    std::cout << "Positive: " << result << std::endl;
}
// 'result' still exists here
```

---

## switch Statement

```cpp
char choice = 'B';

switch (choice) {
    case 'A':
        std::cout << "Starting new game..." << std::endl;
        break;
    case 'B':
        std::cout << "Loading saved game..." << std::endl;
        break;
    case 'C':
        std::cout << "Opening settings..." << std::endl;
        break;
    case 'Q':
        std::cout << "Goodbye!" << std::endl;
        break;
    default:
        std::cout << "Invalid choice" << std::endl;
        break;
}
```

### Key Points

1. **Don't forget `break`!** Without it, execution "falls through" to the next case
2. **Works with**: `int`, `char`, `enum`, and `enum class`
3. **Doesn't work with**: `std::string` (use if/else instead)

### Fall-through (intentional)

Sometimes fall-through is useful:

```cpp
char grade = 'A';

switch (grade) {
    case 'A':
    case 'B':
    case 'C':
        std::cout << "Passing grade" << std::endl;
        break;
    case 'D':
    case 'F':
        std::cout << "Needs improvement" << std::endl;
        break;
}
```

### C++17: switch with initializer

```cpp
switch (char c = getInput(); c) {
    case 'Y':
        // handle yes
        break;
    case 'N':
        // handle no
        break;
}
```

---

## Loops

### for Loop

Basic syntax (same as Java):

```cpp
// Print 1 to 5
for (int i = 1; i <= 5; i++) {
    std::cout << i << std::endl;
}

// Print even numbers 2 to 10
for (int i = 2; i <= 10; i += 2) {
    std::cout << i << std::endl;
}

// Count down
for (int i = 10; i > 0; i--) {
    std::cout << i << std::endl;
}
```

### Range-based for Loop (C++11)

This is like Java's enhanced for loop:

```cpp
#include <vector>
#include <string>

std::vector<std::string> fruits = {"apple", "banana", "cherry"};

// Range-based for loop
for (const std::string& fruit : fruits) {
    std::cout << fruit << std::endl;
}

// Even simpler with auto
for (const auto& fruit : fruits) {
    std::cout << fruit << std::endl;
}
```

**Why `const auto&`?**
- `const` - We won't modify the item
- `auto` - Compiler deduces the type
- `&` - Reference avoids copying (more efficient)

**When to use each form:**
```cpp
// Read-only access (most common)
for (const auto& item : container) { }

// Need to modify items
for (auto& item : container) { }

// Small types (int, char) - copy is fine
for (int num : numbers) { }

// Need the index too? Use traditional for loop
for (size_t i = 0; i < vec.size(); i++) { }
```

### while Loop

```cpp
int countdown = 5;

while (countdown > 0) {
    std::cout << countdown << std::endl;
    countdown--;
}
std::cout << "Liftoff!" << std::endl;
```

### do-while Loop

The key difference: **always executes at least once**!

```cpp
int attempts = 0;

do {
    attempts++;
    std::cout << "Attempt #" << attempts << std::endl;
} while (attempts < 3);
```

**Use case**: Input validation

```cpp
int number;
do {
    std::cout << "Enter a positive number: ";
    std::cin >> number;
} while (number <= 0);
```

---

## break and continue

### break

Exits the loop immediately:

```cpp
for (int i = 1; i <= 10; i++) {
    if (i == 5) {
        break;  // Exit loop when i is 5
    }
    std::cout << i << std::endl;
}
// Output: 1, 2, 3, 4
```

### continue

Skips to the next iteration:

```cpp
for (int i = 1; i <= 5; i++) {
    if (i == 3) {
        continue;  // Skip when i is 3
    }
    std::cout << i << std::endl;
}
// Output: 1, 2, 4, 5
```

### Combined example

```cpp
for (int i = 1; i <= 10; i++) {
    if (i == 5) continue;  // Skip 5
    if (i == 8) break;     // Stop at 8
    std::cout << i << std::endl;
}
// Output: 1, 2, 3, 4, 6, 7
```

---

## Nested Loops

```cpp
// Multiplication table
for (int i = 1; i <= 3; i++) {
    for (int j = 1; j <= 3; j++) {
        std::cout << i * j << " ";
    }
    std::cout << std::endl;
}
// Output:
// 1 2 3
// 2 4 6
// 3 6 9
```

**Note**: `break` and `continue` only affect the innermost loop.

---

## Scope in Loops

Variables declared in loops have limited scope:

```cpp
for (int i = 0; i < 5; i++) {
    int temp = i * 2;  // 'temp' only exists inside loop
    std::cout << temp << std::endl;
}
// 'i' and 'temp' don't exist here!

// If you need the value after the loop:
int i;
for (i = 0; i < 5; i++) {
    // ...
}
std::cout << "Final i: " << i << std::endl;  // i is 5
```

---

## Key Differences from Java

| Feature             | Java                        | C++                                |
|---------------------|-----------------------------|------------------------------------|
| Range-based for     | `for (Type x : collection)` | `for (const auto& x : collection)` |
| switch on String    | Yes (Java 7+)               | No (use if/else)                   |
| if with initializer | No                          | Yes (C++17)                        |
| Scope rules         | Very similar                | Same                               |

---

## Common Mistakes

### 1. Forgetting break in switch

```cpp
// BUG: Falls through to case 'B'!
switch (choice) {
    case 'A':
        doA();
        // Missing break!
    case 'B':
        doB();
        break;
}

// FIX:
switch (choice) {
    case 'A':
        doA();
        break;  // Added break
    case 'B':
        doB();
        break;
}
```

### 2. Off-by-one errors

```cpp
// BUG: Prints 0-4, not 1-5
for (int i = 0; i < 5; i++) {
    std::cout << i << std::endl;
}

// FIX: Start at 1, use <=
for (int i = 1; i <= 5; i++) {
    std::cout << i << std::endl;
}
```

### 3. Infinite loops

```cpp
// BUG: i never changes!
int i = 0;
while (i < 5) {
    std::cout << i << std::endl;
    // Forgot: i++;
}

// BUG: Wrong direction
for (int i = 10; i > 0; i++) {  // Should be i--
    std::cout << i << std::endl;
}
```

### 4. Using = instead of ==

```cpp
int x = 5;

// BUG: This assigns 10 to x, then evaluates to true!
if (x = 10) {
    std::cout << "x is 10" << std::endl;
}

// FIX: Use == for comparison
if (x == 10) {
    std::cout << "x is 10" << std::endl;
}

// TIP: Put literal first to catch this error
if (10 == x) {  // Compiler error if you use =
    // ...
}
```

### 5. Modifying collection while iterating

```cpp
std::vector<int> nums = {1, 2, 3, 4, 5};

// BUG: Undefined behavior!
for (const auto& n : nums) {
    if (n == 3) {
        nums.push_back(6);  // Don't do this!
    }
}

// FIX: Use index-based loop or collect changes, apply after
```

---

## Your Tasks

Complete the TODO functions in [Lab.cpp](Lab.cpp):

1. **TODO 1**: `getGrade(score)` - Return letter grade using if/else
2. **TODO 2**: `isLoanApproved(age, salary)` - Return bool using && operator
3. **TODO 3**: `getMenuResponse(choice)` - Return string using switch
4. **TODO 4**: `getNumbersOneToFive()` - Return vector {1,2,3,4,5} using for loop
5. **TODO 5**: `getEvenNumbers()` - Return vector {2,4,6,8,10} using for loop
6. **TODO 6**: `getCountdown()` - Return vector {5,4,3,2,1} using while loop
7. **TODO 7**: `getAttempts()` - Return vector {1,2,3} using do-while loop
8. **TODO 8**: `uppercaseFruits(fruits)` - Return uppercase strings using range-based for
9. **TODO 9**: `multiplicationTable()` - Return 3x3 table using nested loops
10. **TODO 10**: `filterWithBreakContinue()` - Return filtered vector using break/continue

Each function has instructions directly above it!

---

## Compilation & Testing

### Compile and run your code

```bash
cd c:\Users\ofiel\code\cplusplus\Lab03_ControlFlow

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

### Ternary Operator

Short form of if/else for simple assignments:

```cpp
int score = 85;

// Long form
std::string result;
if (score >= 60) {
    result = "Pass";
} else {
    result = "Fail";
}

// Ternary operator
std::string result = (score >= 60) ? "Pass" : "Fail";
```

### Comma Operator in for Loops

Multiple initializations or increments:

```cpp
// Two variables in one loop
for (int i = 0, j = 10; i < j; i++, j--) {
    std::cout << "i=" << i << ", j=" << j << std::endl;
}
```

### goto Statement

C++ has `goto`, but **avoid it**! It makes code hard to follow:

```cpp
// Don't do this
goto error;
// ...
error:
    std::cerr << "Error occurred" << std::endl;

// Use functions, exceptions, or early returns instead
```

### Labels with break (nested loops)

Unlike Java, C++ doesn't have labeled breaks. To break out of nested loops:

```cpp
// Option 1: Use a flag
bool found = false;
for (int i = 0; i < 10 && !found; i++) {
    for (int j = 0; j < 10 && !found; j++) {
        if (condition) {
            found = true;
        }
    }
}

// Option 2: Use a function and return
void search() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (condition) {
                return;  // Exit both loops
            }
        }
    }
}
```

---

## Key Takeaways

1. **Control flow is almost identical to Java** - easy transition!
2. **Don't forget `break` in switch** - C++ falls through by default
3. **Use range-based for** with `const auto&` for collections
4. **do-while runs at least once** - useful for input validation
5. **Be careful with scope** - loop variables are local to the loop
6. **break exits**, **continue skips** - same as Java

---

## What's Next?

Once you've completed this lab:

1. Read Chapter 12.1 (Functions) in Stroustrup's book
2. Move on to **Lab 4: Functions & Overloading**

Great job mastering control flow!
