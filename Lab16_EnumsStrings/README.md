# Lab 16: Enums & String Parsing

**Phase 3: Object-Oriented Programming**

---

## Overview

This lab teaches two important C++ patterns:
1. An `enum DegreeProgram` with SECURITY, NETWORK, SOFTWARE
2. Parsing comma-separated strings like `"A1,John,Smith,email,20,30,35,40,SECURITY"`

---

## Enum Class

```cpp
// Old C-style enum (avoid)
enum Color { RED, GREEN, BLUE };  // RED = 0, GREEN = 1, BLUE = 2

// Modern C++ enum class (use this!)
enum class DegreeProgram { SECURITY, NETWORK, SOFTWARE };

// Usage:
DegreeProgram dp = DegreeProgram::SECURITY;

// Compare:
if (dp == DegreeProgram::NETWORK) { ... }
```

### Java Comparison

```java
// Java enum — a full class with methods
public enum DegreeProgram {
    SECURITY, NETWORK, SOFTWARE;
}
DegreeProgram dp = DegreeProgram.SECURITY;  // dot notation
```

```cpp
// C++ enum class — just named constants
enum class DegreeProgram { SECURITY, NETWORK, SOFTWARE };
DegreeProgram dp = DegreeProgram::SECURITY;  // :: notation
```

C++ enums don't have built-in `toString()` like Java. You write your own conversion functions.

---

## Converting Enum to/from String

```cpp
std::string degreeProgramToString(DegreeProgram dp) {
    switch (dp) {
        case DegreeProgram::SECURITY: return "SECURITY";
        case DegreeProgram::NETWORK:  return "NETWORK";
        case DegreeProgram::SOFTWARE: return "SOFTWARE";
        default: return "UNKNOWN";
    }
}

DegreeProgram stringToDegreeProgram(const std::string& str) {
    if (str == "SECURITY") return DegreeProgram::SECURITY;
    if (str == "NETWORK")  return DegreeProgram::NETWORK;
    if (str == "SOFTWARE") return DegreeProgram::SOFTWARE;
    return DegreeProgram::SOFTWARE;  // default
}
```

---

## String Parsing

Real projects often give you comma-separated strings like:
```
"A1,John,Smith,John1989@gmail.com,20,30,35,40,SECURITY"
```

You need to split this by commas. Here's how:

### find() — Find a character's position

```cpp
std::string data = "A1,John,Smith";
size_t pos = data.find(',');       // pos = 2 (first comma)
size_t pos2 = data.find(',', 3);   // pos2 = 7 (next comma after index 3)

if (pos == std::string::npos) {
    // comma not found!
}
```

### substr() — Extract a piece

```cpp
std::string data = "A1,John,Smith";
std::string id = data.substr(0, 2);       // "A1" (start at 0, length 2)
std::string rest = data.substr(3);         // "John,Smith" (start at 3, to end)
std::string name = data.substr(3, 4);      // "John" (start at 3, length 4)
```

### Parsing Step by Step

```cpp
std::string data = "A1,John,Smith";

// Field 0: "A1"
size_t pos = data.find(',');                    // pos = 2
std::string field0 = data.substr(0, pos);       // "A1"

// Field 1: "John"
size_t prev = pos + 1;                          // prev = 3
pos = data.find(',', prev);                     // pos = 7
std::string field1 = data.substr(prev, pos - prev);  // "John"

// Field 2: "Smith" (last field — no more commas)
std::string field2 = data.substr(pos + 1);      // "Smith"
```

### stoi() — String to Integer

```cpp
std::string ageStr = "20";
int age = std::stoi(ageStr);  // age = 20
```

---

## Your Tasks

1. **DegreeProgram enum** — define enum and conversion functions
2. **String utilities** — countChar, trim, getField
3. **Student data parser** — parse comma-separated student strings
4. **Email validator** — check for @, ., and no spaces

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab16_EnumsStrings
g++ -Wall -Wextra -std=c++17 -o TestRunner.exe TestRunner.cpp
./TestRunner.exe
```
