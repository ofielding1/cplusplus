# C++ Learning Labs

## Project Structure
- Each lab has `Lab.cpp`, `TestRunner.cpp`, and `README.md`
- TestRunner.cpp does `#define TESTING` then `#include "Lab.cpp"`
- Only compile TestRunner.cpp (it includes Lab.cpp)

## Build & Test
```bash
# Compile and run tests for a lab
g++ -Wall -Wextra -std=c++17 -o TestRunner.exe TestRunner.cpp
./TestRunner.exe
```

## Teaching Style
- User is learning C++ (coming from Java) — give hints, not answers
- Ask "how does X look?" means code review
- Commit & push after each lab is completed
