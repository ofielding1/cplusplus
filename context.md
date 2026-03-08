# C++ Learning Labs - Context Summary

## Project Overview
Creating a series of hands-on coding labs to learn C++ from fundamentals to advanced topics. Building on a completed Java learning path (18 Java labs). Each lab is a standalone folder with:
- **Lab.cpp** - Skeleton code with inline TODOs (student codes this)
- **TestRunner.cpp** - Automated tests with color-coded [PASS]/[FAIL] (no emojis - Windows terminal issues)
- **README.md** - Complete guide with book chapters, examples, and explanations

## Format & Structure
- Simple folder structure: `Lab01_HelloWorld/`, `Lab02_Variables/`, etc.
- Test-driven: Student completes TODOs, runs tests to check
- One lab at a time: Create, adjust based on feedback, move forward
- Progressive difficulty: Start trivial, gradually increase complexity
- **TODO instructions placed directly where code is written** (student is dyslexic, needs less scrolling)
- **Book Integration**: Each README references chapters from "The C++ Programming Language" (4th Ed.) by Stroustrup

## Current Progress

### Completed Labs
- **Lab 1: HelloWorld & Compilation** - #include, std::cout, namespaces, compilation process
- **Lab 2: Variables & Types** - int, double, char, bool, sizeof, const, auto, overflow, static_cast
- **Lab 3: Control Flow & Loops** - if/else, switch, for, while, do-while, range-based for
- **Lab 4: Functions & Overloading** - function basics, default params, overloading, pass-by-value/reference
- **Lab 5: Arrays & Strings** - C-style arrays, std::array, C-strings, std::string
- **Project 1: Text Analyzer** - ✅ COMPLETE - 12 functions implementing text analysis

### In Progress
- **Reinforcement Labs (Lab1a-Lab5a)** - Targeting weaknesses from Project 1

### Next Up
- **Phase 2: Memory & Pointers** - Labs 6-12

## Student Context
- **Strong Java background**: Completed 18 Java labs (fundamentals → OOP → exceptions → ArrayList)
- **Learning style**: Hands-on, deep understanding, test-driven
- **Dyslexic**: TODO instructions placed inline, minimal scrolling
- **Target**: C++17 standard, deep dive into memory/pointers/templates
- **Focus areas**: STL, systems programming, modern C++ idioms, template metaprogramming

## Project 1 Final Report (COMPLETE)

### Strengths Demonstrated
- Asks good "why" questions (like `size_t` vs `int`, how `tolower` works)
- Picks up fixes quickly once the issue is identified
- Good instinct to test incrementally
- Using `const std::string&` for parameters
- Appropriate use of `size_t` for loop indices
- Successfully implemented all 12 functions
- Learned to format output with `ostringstream` and `setprecision`

### Weaknesses Identified → Reinforcement Labs Created

| Issue | Lab to Practice |
|-------|-----------------|
| Boolean logic (De Morgan's Law) | Lab1a_BooleanLogic |
| Bounds checking order | Lab2a_LoopBoundaries |
| One variable, two jobs | Lab3a_StateTracking |
| Off-by-one errors | Lab2a_LoopBoundaries |
| Edge cases (empty input, div by zero) | Lab4a_EdgeCases |
| Array initialization | Lab4a_EdgeCases |
| Trailing/leading extras | Lab4a_EdgeCases |

### C++ Gotchas Encountered (Reference)
- `std::tolower(c)` returns a value, doesn't modify `c` in place
- Comparing C-style arrays with `==` compares memory addresses, not contents
- Short-circuit evaluation: put bounds check BEFORE array access
- `int arr[128];` has garbage values; `int arr[128] = {};` initializes to zero
- Calling `.back()` on empty container crashes - check `.empty()` first


## At the end of each phase create a project to refine the student's knowledge 
Project 1: after lab 5 is complete
Project 2: after lab 12 is complete
Project 3: after lab 18 is complete
ect. 
## Lab Progression Plan (37 Labs Total)

### Phase 1: Quick Basics (Labs 1-5) - Familiar from Java
1. ✅ Lab 1: HelloWorld & Compilation
2. ✅ Lab 2: Variables & Types
3. ✅ Lab 3: Control Flow & Loops
4. ✅ Lab 4: Functions & Overloading
5. ✅ Lab 5: Arrays & Strings
6. ✅ Project 1: Text Analyzer - COMPLETE

### Phase 1a: Reinforcement Labs (Targeting Project 1 Weaknesses) - COMPLETE
- ✅ Lab1a: Boolean Logic - De Morgan's Law, AND vs OR
- ✅ Lab2a: Loop Boundaries - Off-by-one errors, bounds checking
- ✅ Lab3a: State Tracking - Proper variable usage
- ✅ Lab4a: Edge Cases - Empty input, array initialization
- ✅ Lab5a: Integration - All concepts combined

### Phase 2: Memory & Pointers (Labs 6-12) - CURRENT
6. ✅ Lab 6: Introduction to Pointers - *, &, nullptr basics
7. ✅ Lab 7: Pointers & Arrays - array decay, pointer arithmetic
8. ✅ Lab 8: Dynamic Memory (new/delete) - heap allocation
9. ✅ Lab 9: References - aliases, pass-by-reference
10. Lab 10: Const Correctness - const&, pointer-to-const
11. Lab 11: Memory Debugging - safe patterns, bounds checking
12. Lab 12: Smart Pointers Intro - unique_ptr, shared_ptr
- Project 2: Memory Manager - DynamicArray (mini std::vector)

### Phase 3: OOP in C++ (Labs 13-17)
13. ✅ Lab 13: Class Basics - classes, constructors, destructors, const methods
14. ✅ Lab 14: Getters, Setters & Encapsulation - accessors/mutators, validation, print()
15. Lab 15: Header & Source Files - .h/.cpp split, include guards, multi-file compile
16. Lab 16: Enums & String Parsing - enum class, CSV parsing, string utilities
17. Lab 17: Object Arrays & Roster Pattern - Student* arrays, new/delete, memory management

### Phase 4: STL Containers (Labs 19-23)
19. Lab 19: std::vector
20. Lab 20: std::string Deep Dive
21. Lab 21: std::map & std::unordered_map
22. Lab 22: std::set & Other Containers
23. Lab 23: Iterators & Algorithms

### Phase 5: Templates (Labs 24-27)
24. Lab 24: Function Templates
25. Lab 25: Class Templates
26. Lab 26: Template Specialization
27. Lab 27: Advanced Templates

### Phase 6: Modern C++ (Labs 28-37)
28. Lab 28: RAII & Resource Management
29. Lab 29: Move Semantics Deep Dive
30. Lab 30: Exception Handling
31. Lab 31: File I/O
32. Lab 32: Streams & Formatting
33. Lab 33: Lambda Functions
34. Lab 34: C++17 Features Part 1 (optional, variant, any)
35. Lab 35: C++17 Features Part 2 (structured bindings, if constexpr)
36. Lab 36: Namespaces & Multi-file Organization
37. Lab 37: Final Project - Custom Data Structure Library

## Key Design Decisions
- **No emojis in test output** - Use [PASS]/[FAIL] instead (Windows terminal issues)
- Test-first approach: TestRunner validates correctness
- Comprehensive READMEs with book chapter references
- **TODOs placed inline** where code is written (dyslexia-friendly)
- Compilation: `g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram`
- Testing: `g++ -std=c++17 -Wall -Wextra Lab.cpp TestRunner.cpp -o test && ./test.exe`

## Book Integration - "The C++ Programming Language" (4th Edition)
Each lab README includes specific chapter references:
- Lab 1: Ch 1, Ch 2.1-2.3
- Lab 2: Ch 2.2, Ch 6.2
- Lab 3: Ch 2.3, Ch 9.4-9.6
- Lab 4: Ch 2.1, Ch 12.1, Ch 12.3
- Lab 5: Ch 7.2-7.4
- (See CONCEPTS.md for full mapping)

## Technical Environment
- Platform: Windows 11 (win32)
- Working directory: `c:\Users\ofiel\code\cplusplus`
- Compiler: g++ (MinGW)
- C++ Standard: C++17
- Not a git repository

## TestRunner Template (No Emojis!)
```cpp
#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"

// Use [PASS] and [FAIL] instead of checkmarks/X marks
std::cout << GREEN << "[PASS]" << RESET << " " << name << std::endl;
std::cout << RED << "[FAIL]" << RESET << " " << name << std::endl;
```

## README Template Structure
1. Concept Overview
2. Book Reading (with specific chapters)
3. Syntax & Examples
4. Key Differences from Java
5. Common Mistakes
6. Your Tasks (mirrors TODOs)
7. Compilation & Testing
8. Going Deeper

## Concepts to Drill (Reinforce in Future Labs)

### Pass-by-Value vs Pass-by-Reference
**Reinforce in**: Lab 4 (Functions), Lab 9 (References), Lab 13+ (Classes)

```cpp
// SMALL types (int, double, char, bool, pointers) -> pass by VALUE
void process(int x, double y, char c)

// LARGE types (string, vector, custom objects) -> pass by CONST REFERENCE
void process(const std::string& name, const std::vector<int>& data)

// Need to MODIFY the argument? -> pass by REFERENCE (no const)
void increment(int& x)  // modifies original
```

**Rule**: If it's bigger than ~16 bytes or you're unsure, use `const&`

### More concepts to add as they come up:
- (Add new concepts here as student asks about them)

## Notes for Continuation
- Continue one lab at a time
- Wait for student to complete current lab before creating next
- **Place all TODO instructions directly in main()** where code is written
- Keep explanations clear
- Be understanding of spelling variations (student is dyslexic)
- Reference CONCEPTS.md for big-picture concepts
- No emojis in code output (Windows terminal compatibility)

### TODO Instruction Requirements
- **Always specify types clearly**: Include return type and all parameter types in TODO instructions
- **For key concepts**: Have student write ENTIRE function (signature + body), not just fill in body
- **Example format for TODO instructions**:
  ```
  // Return type: void
  // Parameters: int& x, int& y  (two references to int)
  // Write the ENTIRE function below (signature + body):
  ```