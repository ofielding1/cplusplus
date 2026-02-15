# Lab 4a: Array & String Edge Cases (Reinforcement)

**Targeting**: Array initialization, empty inputs, first/last element handling

---

## Why This Lab?

In Project 1, you encountered several edge case issues:

```cpp
// Uninitialized array - contains garbage!
int counts[128];
counts['a']++;  // Adding 1 to garbage = still garbage

// Should be:
int counts[128] = {};  // All zeros
```

```cpp
// Trailing space problem
retString += word + ' ';  // Every word gets trailing space

// Should handle last element specially
```

This lab drills edge case handling until it's automatic.

---

## Array Initialization

### The Critical Difference

```cpp
int arr[100];      // UNINITIALIZED - contains garbage values!
int arr[100] = {}; // ZERO-INITIALIZED - all elements are 0
```

This is one of C++'s biggest gotchas. Unlike Java, C++ doesn't automatically initialize arrays.

### What "Garbage" Looks Like

```cpp
int counts[5];  // Uninitialized
// counts might contain: {-858993460, 32767, 0, 1234567, -1}
// Completely random values left over in memory!

counts[0]++;  // -858993460 + 1 = -858993459 (wrong!)
```

### The Fix

```cpp
int counts[5] = {};  // All zeros: {0, 0, 0, 0, 0}
counts[0]++;         // 0 + 1 = 1 (correct!)
```

---

## Empty Input Handling

**Always ask: "What if the input is empty?"**

### Pattern: Guard Clause

```cpp
std::string process(const std::string& text) {
    if (text.empty()) {
        return "";  // Handle empty case immediately
    }
    // ... rest of function
}
```

### Pattern: Loop Naturally Handles Empty

```cpp
int sum(const std::vector<int>& vec) {
    int total = 0;
    for (int x : vec) {  // If vec is empty, loop body never runs
        total += x;
    }
    return total;  // Returns 0 for empty vector
}
```

### Division by Zero

```cpp
double average(const std::vector<int>& vec) {
    if (vec.empty()) {
        return 0.0;  // Can't divide by zero!
    }
    double sum = 0;
    for (int x : vec) sum += x;
    return sum / vec.size();
}
```

---

## First/Last Element Special Handling

### The Trailing Delimiter Problem

```cpp
// WRONG: Adds delimiter after every element
std::string result = "";
for (const auto& word : words) {
    result += word + ",";
}
// Result: "a,b,c," (trailing comma!)

// RIGHT: Handle first element specially
std::string result = "";
for (size_t i = 0; i < words.size(); i++) {
    if (i > 0) result += ",";  // Delimiter BEFORE (except first)
    result += words[i];
}
// Result: "a,b,c" (no trailing comma)
```

### Alternative: Handle Last Element

```cpp
for (size_t i = 0; i < words.size(); i++) {
    result += words[i];
    if (i < words.size() - 1) {  // Not the last element
        result += ",";
    }
}
```

### The "After Loop" Check

Don't forget state that might be pending at the end:

```cpp
// Splitting a string
std::string current = "";
for (char c : text) {
    if (c == delimiter) {
        result.push_back(current);
        current = "";
    } else {
        current += c;
    }
}
// DON'T FORGET: The last word isn't followed by a delimiter!
result.push_back(current);
```

---

## The Edge Case Checklist

Before submitting any function, test with:

1. **Empty input** - `""`, `{}`, `0`
2. **Single element** - `"x"`, `{5}`, `1`
3. **Two elements** - Often reveals off-by-one errors
4. **All same** - `"aaa"`, `{1, 1, 1}`
5. **Boundary values** - First element, last element, min/max
6. **Special positions** - Delimiter at start, delimiter at end

---

## Your Tasks

Implement 6 functions in `Lab.cpp`:

1. **histogram** - Count letter frequencies (array initialization critical!)
2. **normalizeSpaces** - Handle leading, trailing, multiple spaces
3. **splitString** - Handle empty string, no delimiter, consecutive delimiters
4. **joinStrings** - No trailing delimiter!
5. **rotateLeft** - Handle k=0, k >= size, empty vector
6. **removeDuplicates** - Handle empty, single element, no duplicates

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab4a_EdgeCases

# Compile and run your code
g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram
./myprogram.exe

# Run the automated tests
g++ -std=c++17 -Wall -Wextra TestRunner.cpp -o test
./test.exe
```

---

## Mental Checklist

Before writing any function:

1. **What if empty?** How should empty input be handled?
2. **What if single element?** Does my logic work?
3. **Array initialization?** Am I using `= {}` for counting arrays?
4. **First/last element?** Do I need special handling?
5. **After the loop?** Is there pending state to process?
6. **Division?** Could the divisor be zero?

---

## What's Next?

Lab 5a is the **Integration Challenge** - you'll combine all these concepts in more complex problems that test everything you've learned.
