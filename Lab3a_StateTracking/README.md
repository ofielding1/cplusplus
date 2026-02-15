# Lab 3a: Variables & State Tracking (Reinforcement)

**Targeting**: One variable for two jobs, proper state management

---

## Why This Lab?

In Project 1, you wrote:
```cpp
int currLongest = 0;
for (int i = 0; i < 128; i++) {
    if (counts[i] > currLongest) {  // Comparing COUNT
        currLongest = i;             // But storing INDEX!
    }
}
```

You used `currLongest` for two purposes:
1. As the highest **count** (in the comparison)
2. As the **index** of that count (in the assignment)

This lab drills proper state tracking until it's automatic.

---

## The Golden Rule

> **If you're comparing X but storing Y, you need two variables.**

```cpp
// WRONG: One variable, two jobs
int best = 0;
for (...) {
    if (values[i] > best) {  // Comparing value
        best = i;             // Storing index (?!)
    }
}

// RIGHT: Two variables, two jobs
int bestValue = INT_MIN;
int bestIndex = -1;
for (...) {
    if (values[i] > bestValue) {
        bestValue = values[i];  // Store the value
        bestIndex = i;          // Store the index
    }
}
```

---

## Common State Tracking Patterns

### Pattern 1: Finding Min AND Max

```cpp
// Need TWO variables
int minVal = INT_MAX;
int maxVal = INT_MIN;

for (int x : vec) {
    if (x < minVal) minVal = x;
    if (x > maxVal) maxVal = x;
}
```

### Pattern 2: Tracking Current AND Best

```cpp
// For "longest streak" problems
int currentStreak = 0;
int maxStreak = 0;

for (...) {
    if (continuesStreak) {
        currentStreak++;
    } else {
        maxStreak = std::max(maxStreak, currentStreak);
        currentStreak = 1;  // Reset
    }
}
// Don't forget the final check!
maxStreak = std::max(maxStreak, currentStreak);
```

### Pattern 3: Tracking Previous State

```cpp
// For "transition counting" problems
bool wasLetter = false;

for (char c : text) {
    bool isLetter = std::isalpha(c);

    if (!wasLetter && isLetter) {
        // Transition INTO a word
        wordStarts++;
    }
    if (wasLetter && !isLetter) {
        // Transition OUT OF a word
        wordEnds++;
    }

    wasLetter = isLetter;  // Update state
}
```

### Pattern 4: Running Totals

```cpp
// For "running average" problems
double sum = 0;
int count = 0;

for (int x : vec) {
    sum += x;
    count++;
    double avg = sum / count;
    // Use avg...
}
```

---

## Variable Naming Matters

Name variables by **what they store**, not how they're used:

```cpp
// BAD: What does "best" store? Value? Index? Count?
int best = 0;

// GOOD: Crystal clear
int highestCount = 0;
int indexOfHighest = -1;
```

---

## The "End of Loop" Trap

When tracking streaks or runs, don't forget the final check:

```cpp
// WRONG: Misses streak if it ends at the last element
for (int i = 0; i < size; i++) {
    if (arr[i] == arr[i-1]) {
        currentStreak++;
    } else {
        maxStreak = std::max(maxStreak, currentStreak);
        currentStreak = 1;
    }
}
// Oops! What if the longest streak is at the end?

// RIGHT: Check after the loop
for (...) {
    // ... same as above ...
}
maxStreak = std::max(maxStreak, currentStreak);  // Final check!
```

---

## Your Tasks

Implement 6 functions in `Lab.cpp`:

1. **findMinMax** - Track min AND max (two separate things)
2. **secondLargest** - Track first AND second largest
3. **countTransitions** - Track two counts AND previous state
4. **runningAverage** - Track running sum AND count
5. **findPeaks** - Compare with both neighbors
6. **longestStreak** - Track current streak AND max streak

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab3a_StateTracking

# Compile and run your code
g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram
./myprogram.exe

# Run the automated tests
g++ -std=c++17 -Wall -Wextra TestRunner.cpp -o test
./test.exe
```

---

## Mental Checklist

Before writing a loop that tracks state:

1. **What am I tracking?** List ALL the things you need to remember.
2. **One variable per thing?** Each piece of state gets its own variable.
3. **Good names?** Variable names should say exactly what they store.
4. **End of loop?** Do I need a final check after the loop?
5. **Initial values?** What should each variable start at?

---

## What's Next?

After mastering state tracking, Lab 4a will tackle **edge cases** - empty inputs, array initialization, and handling first/last elements specially.
