# Lab 15: Header & Source Files

**Phase 3: Object-Oriented Programming**

---

## Overview

In Java, one file = one class. In C++, you SPLIT each class into two files:
- **`.h` (header)** — class declaration (WHAT it can do)
- **`.cpp` (source)** — class implementation (HOW it does it)

This is exactly how the WGU project is structured: `student.h` / `student.cpp` and `roster.h` / `roster.cpp`.

---

## The Pattern

```
Animal.h                          Animal.cpp
+--------------------------+      +--------------------------+
| #ifndef ANIMAL_H         |      | #include "Animal.h"      |
| #define ANIMAL_H         |      |                          |
|                          |      | Animal::Animal() {       |
| class Animal {           |      |     name = "Unknown";    |
| private:                 |      | }                        |
|     std::string name;    |      |                          |
| public:                  |      | std::string              |
|     Animal();            |      | Animal::getName() const {|
|     std::string getName()|      |     return name;         |
|         const;           |      | }                        |
| };                       |      +--------------------------+
|                          |
| #endif                   |
+--------------------------+
```

---

## Java Comparison

```java
// Java: ONE file does it all
// Animal.java
public class Animal {
    private String name;

    public Animal() { this.name = "Unknown"; }
    public String getName() { return name; }
}
```

```cpp
// C++: SPLIT into two files

// Animal.h — DECLARATIONS only
#ifndef ANIMAL_H
#define ANIMAL_H
#include <string>

class Animal {
private:
    std::string name;
public:
    Animal();
    std::string getName() const;   // no body! just semicolon
};
#endif

// Animal.cpp — IMPLEMENTATIONS
#include "Animal.h"

Animal::Animal() {
    name = "Unknown";
}

std::string Animal::getName() const {
    return name;
}
```

---

## Include Guards

Without include guards, if two files both `#include "Animal.h"`, the class gets defined twice and the compiler errors out.

```cpp
#ifndef ANIMAL_H    // "if not defined ANIMAL_H"
#define ANIMAL_H    // "define it now"

// ... class goes here ...

#endif              // "end of the guard"
```

The first time `Animal.h` is included, `ANIMAL_H` isn't defined yet, so the code runs and defines it. The second time, `ANIMAL_H` is already defined, so the entire file is skipped.

**Modern alternative:** `#pragma once` (one line, same effect, but not technically standard)

---

## The ClassName:: Prefix

When defining methods outside the class, you MUST use `ClassName::`:

```cpp
// In the .cpp file:
std::string Animal::getName() const {
//          ^^^^^^^^ tells compiler this belongs to Animal class
    return name;
}
```

Without `Animal::`, the compiler thinks it's a free function, not a method.

---

## Compilation Changes

Before (single file):
```bash
g++ -std=c++17 -o TestRunner.exe TestRunner.cpp
```

Now (multiple files):
```bash
g++ -std=c++17 -o TestRunner.exe TestRunner.cpp Animal.cpp Calculator.cpp
```

You must list ALL `.cpp` files. Header files are NOT listed — they get pulled in by `#include`.

---

## Common Errors

| Error | Cause |
|-------|-------|
| `redefinition of 'class Animal'` | Missing include guards |
| `undefined reference to 'Animal::getName()'` | Forgot to list `.cpp` file in compile command |
| `'name' was not declared` | Forgot `#include "Animal.h"` in the `.cpp` file |
| `'Animal' has not been declared` | Forgot `Animal::` prefix on method |

---

## Your Tasks

This lab has MORE files than usual:

1. **Animal.h** — PROVIDED for you (study the pattern)
2. **Animal.cpp** — Implement all Animal methods (TODO)
3. **Calculator.h** — Write the ENTIRE header file from scratch (TODO)
4. **Calculator.cpp** — Implement all Calculator methods (TODO)

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab15_HeaderFiles

# Compile — note ALL .cpp files listed!
g++ -Wall -Wextra -std=c++17 -o TestRunner.exe TestRunner.cpp Animal.cpp Calculator.cpp
./TestRunner.exe
```

---

## This Is the WGU Pattern

Your WGU project uses the exact same structure:

| WGU File | What It Contains |
|----------|-----------------|
| `degree.h` | `enum DegreeProgram` declaration |
| `student.h` | `class Student` declaration |
| `student.cpp` | `Student` method implementations |
| `roster.h` | `class Roster` declaration |
| `roster.cpp` | `Roster` method implementations |
| `main.cpp` | `main()` function |

Compile: `g++ main.cpp student.cpp roster.cpp -o main.exe`
