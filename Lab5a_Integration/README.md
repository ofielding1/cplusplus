# Lab 5a: Integration Challenge (Reinforcement)

**Combining**: All concepts from Labs 1a-4a

---

## Why This Lab?

You've practiced individual skills:
- **Lab 1a**: Boolean logic
- **Lab 2a**: Loop boundaries
- **Lab 3a**: State tracking
- **Lab 4a**: Edge cases

Now it's time to combine them. Each problem in this lab requires **multiple skills working together**.

---

## The Integration Mindset

Real-world problems don't come labeled "this is a loop boundary problem." You need to:

1. **Analyze** - What does this problem need?
2. **Decompose** - Break it into parts
3. **Apply** - Use the right techniques for each part
4. **Verify** - Test edge cases

---

## Problem Breakdown Guide

### parseNumbers
```
Concepts needed:
├── State tracking (am I in a number? is it negative?)
├── Loop boundaries (process last number after loop)
└── Edge cases (empty string, no numbers)
```

### compressString
```
Concepts needed:
├── State tracking (current char, current count)
├── Loop boundaries (output last run after loop)
└── Edge cases (empty string, single char)
```

### isAnagram
```
Concepts needed:
├── Array initialization (character counts MUST be zeroed)
├── Boolean logic (all counts must match)
└── Edge cases (empty strings, case insensitivity)
```

### findMissingNumber
```
Concepts needed:
├── Edge cases (empty vector)
└── Math insight (expected sum vs actual sum)
```

### validateBrackets
```
Concepts needed:
├── State tracking (stack of open brackets)
├── Boolean logic (matching pairs)
└── Edge cases (empty string, closing when stack empty)
```

---

## The "What Could Go Wrong?" Checklist

Before writing each function, ask:

### Input Edge Cases
- [ ] Empty input?
- [ ] Single element/character?
- [ ] All same values?

### Loop Issues
- [ ] Off-by-one at start?
- [ ] Off-by-one at end?
- [ ] Process pending state after loop?

### State Issues
- [ ] Arrays initialized?
- [ ] Using separate variables for separate things?
- [ ] State properly reset between iterations?

### Logic Issues
- [ ] AND vs OR correct?
- [ ] Bounds checked before access?
- [ ] Division by zero possible?

---

## Debugging Strategy

When something doesn't work:

1. **Print state** - Add debug output showing your variables
2. **Trace manually** - Walk through with a simple input
3. **Test edge cases** - Try empty, single element, boundaries
4. **Check the "usual suspects"**:
   - Array initialization
   - Loop condition (< vs <=, > vs >=)
   - After-loop processing
   - Boolean operator (AND vs OR)

---

## Your Tasks

Implement 5 functions in `Lab.cpp`:

1. **parseNumbers** - Extract integers from text
2. **compressString** - Run-length encoding
3. **isAnagram** - Check if two strings are anagrams
4. **findMissingNumber** - Find missing number in sequence
5. **validateBrackets** - Check balanced brackets

Each combines multiple concepts. Think before you code!

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab5a_Integration

# Compile and run your code
g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram
./myprogram.exe

# Run the automated tests
g++ -std=c++17 -Wall -Wextra TestRunner.cpp -o test
./test.exe
```

---

## Congratulations!

If you complete this lab successfully, you've mastered the fundamentals that tripped you up in Project 1:

- **Boolean logic** - No more AND/OR confusion
- **Loop boundaries** - No more off-by-one errors
- **State tracking** - Proper variable usage
- **Edge cases** - Defensive programming mindset

You're ready to tackle Phase 2: **Memory & Pointers**!

---

## Final Advice

The patterns you've learned apply everywhere:

| Pattern | Where You'll Use It |
|---------|---------------------|
| "Check bounds before access" | Pointers, arrays, iterators |
| "Initialize before use" | Dynamic memory, objects |
| "Separate variables for separate things" | Class design, algorithms |
| "Handle empty/edge cases" | Every function you write |

These aren't just "beginner mistakes" - professionals make them too. The difference is knowing to check for them.

Good luck!
