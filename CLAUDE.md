# C++ Learning Labs

## Project Structure
- Each lab has `Lab.cpp`, `TestRunner.cpp`, and `README.md`
- TestRunner.cpp does `#define TESTING` then `#include "Lab.cpp"`
- Only compile TestRunner.cpp (it includes Lab.cpp)
- Exception: Lab15_HeaderFiles uses multi-file compilation (Animal.h/cpp, Calculator.h/cpp)

## Build & Test
```bash
# Standard labs (most labs):
g++ -Wall -Wextra -std=c++17 -o TestRunner.exe TestRunner.cpp
./TestRunner.exe

# Lab15 (multi-file):
g++ -Wall -Wextra -std=c++17 -o TestRunner.exe TestRunner.cpp Animal.cpp Calculator.cpp
```

## Teaching Style
- User is learning C++ (coming from Java) — give hints, not answers
- "how does X look?" = code review request
- Commit & push after each lab is completed
- User is dyslexic — place TODO instructions inline, minimize scrolling

## Lab Progress
### Phase 1 (Basics) - COMPLETE: Labs 1-5, Project01
### Phase 1a (Reinforcement) - COMPLETE: Labs 1a-5a
### Phase 2 (Memory & Pointers) - COMPLETE: Labs 6-12, Project02
### Phase 3 (OOP) - IN PROGRESS
- Lab13_ClassBasics: COMPLETE (classes, constructors, destructors, const methods)
- Lab14_GettersSetters: COMPLETE (encapsulation, accessors/mutators, print())
- Lab15_HeaderFiles: TODO (.h/.cpp split, include guards, multi-file compile)
- Lab16_EnumsStrings: TODO (enum class, string parsing CSV)
- Lab17_ObjectArrays: TODO (Student* arrays, Roster pattern with new/delete)
