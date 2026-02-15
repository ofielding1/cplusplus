# Lab 1a: Boolean Logic & Conditions (Reinforcement)

**Targeting**: De Morgan's Law, complex boolean expressions, operator precedence

---

## Why This Lab?

In Project 1, you wrote:
```cpp
if(c != 'a' || c != 'e' || c != 'i' || c != 'o' || c != 'u')  // WRONG!
```

This is **always true** because any character is either "not a" OR "not e". You meant to use `&&`.

This lab drills boolean logic until it becomes second nature.

---

## De Morgan's Law

This is the key concept:

```
NOT (A AND B)  =  (NOT A) OR (NOT B)
NOT (A OR B)   =  (NOT A) AND (NOT B)
```

### Practical Example

"x is a vowel" means:
```cpp
x == 'a' || x == 'e' || x == 'i' || x == 'o' || x == 'u'
```

"x is NOT a vowel" means:
```cpp
!(x == 'a' || x == 'e' || x == 'i' || x == 'o' || x == 'u')
```

By De Morgan's Law, this equals:
```cpp
x != 'a' && x != 'e' && x != 'i' && x != 'o' && x != 'u'
```

Notice: when you negate, `||` becomes `&&` and vice versa!

---

## Truth Tables

### AND (&&)
| A | B | A && B |
|---|---|--------|
| T | T | **T**  |
| T | F | F      |
| F | T | F      |
| F | F | F      |

ALL must be true for AND to be true.

### OR (||)
| A | B | A \|\| B |
|---|---|----------|
| T | T | T        |
| T | F | **T**    |
| F | T | **T**    |
| F | F | F        |

ANY being true makes OR true.

---

## Common Pitfalls

### Pitfall 1: Wrong Operator for "Not Any"

```cpp
// WRONG: "x is not a, e, i, o, or u"
if (x != 'a' || x != 'e')  // Always true!

// RIGHT: "x is not a AND not e AND not i..."
if (x != 'a' && x != 'e' && x != 'i' && x != 'o' && x != 'u')
```

### Pitfall 2: Forgetting Operator Precedence

```cpp
// WRONG: Programmer thinks this checks (height >= 48) OR (age >= 12 AND height >= 42)
if (height >= 48 || age >= 12 && height >= 42)  // && binds first!

// This actually parses as:
if (height >= 48 || (age >= 12 && height >= 42))  // Happens to be correct here!

// BEST: Always use parentheses to make intent clear
if ((height >= 48) || (age >= 12 && height >= 42))
```

### Pitfall 3: Checking Multiple Conditions

```cpp
// WRONG: Does NOT check if x is between 1 and 10
if (1 < x < 10)  // In C++, this compiles but doesn't do what you think!

// RIGHT:
if (x > 1 && x < 10)
```

---

## Short-Circuit Evaluation

C++ stops evaluating as soon as the result is known:

```cpp
// If ptr is null, the second part is NEVER evaluated (no crash!)
if (ptr != nullptr && ptr->value > 0)

// If first condition is true, second part is NEVER evaluated
if (isValid || expensiveCheck())  // expensiveCheck() might not run
```

This is why bounds checking order matters:
```cpp
// SAFE: checks bounds first
if (i < size && arr[i] == target)

// UNSAFE: might access out of bounds before checking!
if (arr[i] == target && i < size)
```

---

## Your Tasks

Implement 6 functions in `Lab.cpp`:

1. **isValidPassword** - Check length >= 8 AND has digit AND has uppercase
2. **isVowel** - Simple vowel check (practice positive logic)
3. **isLeapYear** - Complex condition with AND/OR
4. **canRide** - OR with nested AND (operator precedence)
5. **isValidTriangle** - Multiple AND conditions
6. **isInRange** - Inclusive vs exclusive bounds

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab1a_BooleanLogic

# Compile and run your code
g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram
./myprogram.exe

# Run the automated tests
g++ -std=c++17 -Wall -Wextra TestRunner.cpp -o test
./test.exe
```

---

## Mental Checklist

Before writing a boolean expression, ask yourself:

1. **Do ALL conditions need to be true?** → Use `&&`
2. **Does ANY condition make it true?** → Use `||`
3. **Am I negating a compound condition?** → Remember De Morgan's Law
4. **Is my operator precedence clear?** → Add parentheses
5. **Am I checking a range?** → Use `min < x && x < max`, not `min < x < max`

---

## What's Next?

After mastering boolean logic, Lab 2a will tackle **loop boundaries and off-by-one errors** - another common source of bugs from Project 1.
