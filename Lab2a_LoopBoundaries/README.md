# Lab 2a: Loop Boundaries & Edge Cases (Reinforcement)

**Targeting**: Off-by-one errors, bounds checking order, empty input handling

---

## Why This Lab?

In Project 1, you wrote:
```cpp
for(int i = int(fullWords.size()) - 1; i > 0; i--)  // MISSES index 0!
```

This skipped the first element because `i > 0` stops when `i` reaches 0. You needed `i >= 0`.

This lab drills loop boundaries until they're automatic.

---

## The Off-By-One Hall of Fame

### Mistake 1: Using `>` instead of `>=`

```cpp
// WRONG: Misses index 0
for (int i = size - 1; i > 0; i--)

// RIGHT: Includes index 0
for (int i = size - 1; i >= 0; i--)
```

### Mistake 2: Using `<=` instead of `<`

```cpp
// WRONG: Goes one past the end (undefined behavior!)
for (int i = 0; i <= vec.size(); i++)

// RIGHT: Stops at the last valid index
for (int i = 0; i < vec.size(); i++)
```

### Mistake 3: Wrong direction for finding "last"

```cpp
// INEFFICIENT: Loops through everything
int lastIndex = -1;
for (int i = 0; i < size; i++) {
    if (arr[i] == target) lastIndex = i;  // keeps updating
}

// BETTER: Loop backwards, return immediately
for (int i = size - 1; i >= 0; i--) {
    if (arr[i] == target) return i;  // first hit is the last occurrence
}
```

---

## Bounds Checking Order

**CRITICAL**: Check bounds BEFORE accessing!

```cpp
// WRONG: Accesses arr[i] before checking if i is valid
while (arr[i] == target && i < size)

// RIGHT: Check bounds first (short-circuit saves you)
while (i < size && arr[i] == target)
```

If `i >= size`, the left side is false, and C++ doesn't evaluate the right side. This prevents the crash.

---

## The Empty Input Problem

Always ask: **"What if the input is empty?"**

```cpp
// This crashes if vec is empty!
int first = vec[0];  // index 0 doesn't exist

// This works fine (loop body never executes)
for (int i = 0; i < vec.size(); i++) {
    // ...
}
```

---

## Two-Pointer Technique

For problems like reversing or checking palindromes:

```cpp
int left = 0;
int right = size - 1;

while (left < right) {  // When they meet or cross, we're done
    // Do something with arr[left] and arr[right]
    left++;
    right--;
}
```

**Why `left < right`?**
- If they're equal, we're at the middle element (no swap needed)
- If left > right, we've processed everything

---

## Mental Checklist for Loops

Before writing a loop, ask:

1. **Start value**: Where do I begin? (Usually 0 or size-1)
2. **End condition**: When do I stop? (< vs <= or > vs >=)
3. **Step direction**: Am I going forward (++) or backward (--)?
4. **Empty case**: What if there are 0 elements?
5. **Single element**: What if there's exactly 1 element?
6. **Bounds check**: Am I checking bounds before accessing?

---

## Trace Through Examples

Always trace with small inputs:

**Example**: Loop from index 4 down to 0
```
i = 4: process, then i-- = 3
i = 3: process, then i-- = 2
i = 2: process, then i-- = 1
i = 1: process, then i-- = 0
i = 0: process, then i-- = -1
i = -1: loop condition fails, exit

Did we process index 0? YES (with i >= 0)
Would we with i > 0? NO (stops when i = 0)
```

---

## Your Tasks

Implement 6 functions in `Lab.cpp`:

1. **sumRange** - Sum integers from start to end INCLUSIVE
2. **findFirst** - Find first occurrence (handle empty vector)
3. **findLast** - Find last occurrence (loop direction matters!)
4. **reverseInPlace** - Two-pointer swap (off-by-one trap)
5. **isPalindrome** - Two pointers with bounds checking
6. **countInRange** - Count elements in [min, max] inclusive

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab2a_LoopBoundaries

# Compile and run your code
g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram
./myprogram.exe

# Run the automated tests
g++ -std=c++17 -Wall -Wextra TestRunner.cpp -o test
./test.exe
```

---

## What's Next?

After mastering loop boundaries, Lab 3a will tackle **state tracking** - using the right number of variables for the right purposes (another Project 1 issue).
