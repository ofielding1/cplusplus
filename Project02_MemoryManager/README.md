# Project 2: Memory Manager

**Phase 2 Capstone** - Build your own mini std::vector

---

## Overview

This project puts ALL of Phase 2 together. You'll build a `DynamicArray` -- a resizable array that grows automatically when full. This is essentially what `std::vector<int>` does internally!

---

## Skills Tested

| Lab | Concept | How It's Used Here |
|-----|---------|-------------------|
| Lab 6 | Pointers | `data` is a pointer to heap memory |
| Lab 7 | Pointer arithmetic | Shifting elements in insertAt/removeAt |
| Lab 8 | new/delete | Allocating and freeing the internal array |
| Lab 9 | References | `DynamicArray&` parameters to modify the struct |
| Lab 10 | Const correctness | `const DynamicArray&` for read-only functions |
| Lab 11 | Safe patterns | Null checks, bounds checking, safe cleanup |
| Lab 12 | Smart pointers | Understanding what vector does automatically |

---

## The DynamicArray Struct

```cpp
struct DynamicArray {
    int* data;      // Heap-allocated array of ints
    int size;       // Number of elements currently stored
    int capacity;   // Total allocated space
};
```

### Size vs Capacity

```
capacity = 8:  [10] [20] [30] [ ] [ ] [ ] [ ] [ ]
                ^----- size = 3 ----^
                ^------------ capacity = 8 ----------------^

- size: How many elements are actually stored
- capacity: How much space is allocated
- size <= capacity always!
```

When `size == capacity`, the array is full. To add more, you must **grow**: allocate a bigger array, copy everything, delete the old one.

---

## How std::vector Works

This is exactly what you're implementing:

```
pushBack(arr, 40) when size == capacity:

Step 1: Allocate new array (2x capacity)
  Old: [10] [20] [30]        (capacity 3)
  New: [ ] [ ] [ ] [ ] [ ] [ ]   (capacity 6)

Step 2: Copy elements
  New: [10] [20] [30] [ ] [ ] [ ]

Step 3: Delete old array

Step 4: Add new element
  New: [10] [20] [30] [40] [ ] [ ]
       size = 4, capacity = 6
```

---

## Java Comparison

| Operation | Java ArrayList | Your DynamicArray |
|-----------|---------------|-------------------|
| Create | `new ArrayList<>()` | `init(arr)` |
| Add | `list.add(42)` | `pushBack(arr, 42)` |
| Remove last | (no direct method) | `popBack(arr)` |
| Get | `list.get(0)` | `get(arr, 0)` |
| Set | `list.set(0, 99)` | `set(arr, 0, 99)` |
| Find | `list.indexOf(42)` | `find(arr, 42)` |
| Print | `list.toString()` | `toString(arr)` |
| Insert | `list.add(1, 20)` | `insertAt(arr, 1, 20)` |
| Remove at | `list.remove(1)` | `removeAt(arr, 1)` |
| Clean up | (GC handles it) | `destroy(arr)` |

**Key difference**: Java's ArrayList manages memory automatically. Your DynamicArray requires explicit `init()` and `destroy()`. In Phase 3, you'll learn how C++ classes can make this automatic with constructors and destructors!

---

## Your Tasks

Implement 10 functions in `Lab.cpp`:

### Setup & Cleanup
1. **init** - Allocate initial storage, set size=0
2. **destroy** - Free memory, reset to empty state

### Core Operations
3. **pushBack** - Add element to end (grow if full)
4. **popBack** - Remove and return last element
5. **get** - Read element at index (bounds-checked)
6. **set** - Write element at index (bounds-checked)

### Search & Display
7. **find** - Find first occurrence of value
8. **toString** - Format as "[1, 2, 3]"

### Advanced
9. **insertAt** - Insert at position, shift elements right
10. **removeAt** - Remove at position, shift elements left

---

## Common Pitfalls

### Pitfall 1: Forgetting to Grow
```cpp
// WRONG: Just writing past the end
data[size] = value;  // If size == capacity, buffer overflow!
size++;

// RIGHT: Check and grow first
if (size == capacity) {
    // ... grow logic ...
}
data[size] = value;
size++;
```

### Pitfall 2: Wrong Shift Direction
```cpp
// insertAt: shift RIGHT (from back to front!)
for (int i = size - 1; i >= index; i--) {
    data[i + 1] = data[i];  // Move each element right
}

// removeAt: shift LEFT (from front to back!)
for (int i = index; i < size - 1; i++) {
    data[i] = data[i + 1];  // Move each element left
}
```

### Pitfall 3: Memory Leak on Grow
```cpp
// WRONG: Losing the old pointer
data = new int[newCapacity];  // Old data is leaked!

// RIGHT: Save, copy, delete, then reassign
int* newData = new int[newCapacity];
// ... copy elements ...
delete[] data;
data = newData;
```

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Project02_MemoryManager

# Compile and run your code
g++ -std=c++17 -Wall -Wextra Lab.cpp -o myprogram
.\myprogram.exe

# Run the automated tests
g++ -std=c++17 -Wall -Wextra TestRunner.cpp -o TestRunner
.\TestRunner.exe
```

---

## Mental Checklist

Before each function:

1. **Am I modifying the array?** Yes -> `DynamicArray&`. No -> `const DynamicArray&`
2. **Am I accessing data[i]?** Check bounds first: `0 <= i < size`
3. **Am I at capacity?** Must grow before adding
4. **Am I shifting elements?** insertAt: right-to-left. removeAt: left-to-right
5. **Am I deleting memory?** Set pointer to nullptr after delete

---

## Book Reference

"The C++ Programming Language" (4th Edition):
- Chapter 11.2: Free Store
- Chapter 13.6: vector Implementation
- Chapter 4.4.1: Containers

---

## What's Next?

You've completed Phase 2! You understand C++'s memory model -- pointers, heap allocation, references, const correctness, and smart pointers.

Notice how your `DynamicArray` requires manual `init()` and `destroy()` calls. What if the compiler could call these automatically? That's exactly what **constructors** and **destructors** do!

**Phase 3: OOP in C++** will teach you classes, constructors, destructors, and the Rule of Three -- turning your DynamicArray into a proper C++ class that manages its own memory.
