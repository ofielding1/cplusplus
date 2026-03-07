# Lab 17: Object Arrays & the Roster Pattern

## Phase 3: Object-Oriented Programming | CAPSTONE PREP

**This is your final lab before the WGU capstone project.** The `Roster` class you build here is essentially the same class you will build for C867. Master this, and the capstone will feel like a review.

---

## The Big Idea: Arrays of Object Pointers

In Java, you store objects in an `ArrayList` and Java handles all the memory:

```java
ArrayList<Student> roster = new ArrayList<>();
roster.add(new Student("A1", "John", ...));
// Java's garbage collector cleans up when you're done
```

In C++, **you** are the garbage collector. You use a raw array of **pointers** and manage every `new` and `delete` yourself:

```cpp
Student* classRosterArray[5];              // Array of 5 pointers
classRosterArray[0] = new Student(...);    // YOU allocate
delete classRosterArray[0];               // YOU deallocate
classRosterArray[0] = nullptr;            // YOU clean up the pointer
```

---

## How It Works in Memory

```
classRosterArray (on the stack):

  Index:    [0]       [1]       [2]       [3]       [4]
  Value:    ptr       ptr       ptr       nullptr   nullptr
             |         |         |
             v         v         v
          Student   Student   Student
          (heap)    (heap)    (heap)
          ID: A1    ID: A2    ID: A3
```

The array itself lives on the **stack** (it's a local variable).
Each `Student` object lives on the **heap** (created with `new`).
The array holds **pointers** (addresses) to those heap objects.

---

## Key Patterns

### Creating Objects with `new`

```cpp
// Java:  Student s = new Student("A1", "John", ...);  // reference on stack, object on heap
// C++:   Student* s = new Student("A1", "John", ...); // pointer on stack, object on heap

classRosterArray[0] = new Student("A1", "John", "Smith", "john@email.com",
                                   20, 30, 35, 40, DegreeProgram::SECURITY);
```

Note: This is `new Student(...)` for a single object, NOT `new Student[5]` (that would be an array of Students).

### Deleting Objects with `delete`

```cpp
delete classRosterArray[i];       // Free the heap memory
classRosterArray[i] = nullptr;    // Mark the slot as empty
```

Always set to `nullptr` after delete! This prevents:
- **Dangling pointers**: accessing memory that's already been freed
- **Double delete**: accidentally deleting the same memory twice

### The Destructor Cleanup Pattern

Your destructor must clean up ALL remaining students:

```cpp
~Roster() {
    for (int i = 0; i < 5; i++) {
        if (classRosterArray[i] != nullptr) {
            delete classRosterArray[i];
            classRosterArray[i] = nullptr;
        }
    }
}
```

In Java, the garbage collector does this automatically. In C++, if you forget this, you get a **memory leak** -- the Student objects stay on the heap forever (until the program ends).

### The Remove Pattern

Finding and removing an object from the array:

```cpp
void remove(std::string studentID) {
    for (int i = 0; i < 5; i++) {
        if (classRosterArray[i] != nullptr &&
            classRosterArray[i]->getStudentID() == studentID) {
            delete classRosterArray[i];
            classRosterArray[i] = nullptr;
            return;
        }
    }
    // If we get here, student was not found
    std::cout << "Student with ID " << studentID << " not found." << std::endl;
}
```

**Important**: Always check for `nullptr` BEFORE accessing the pointer. If you do `classRosterArray[i]->getStudentID()` on a null pointer, your program crashes.

---

## What You Will Implement

The `Student` class and `DegreeProgram` enum are provided (fully working).

You implement the **Roster** class with:

| Method | What It Does |
|--------|-------------|
| `Roster()` | Constructor: initialize all 5 pointers to nullptr |
| `~Roster()` | Destructor: delete all students, set to nullptr |
| `add(...)` | Create new Student with `new`, store in next slot |
| `remove(id)` | Find by ID, `delete` it, set to nullptr |
| `printAll()` | Loop and call `print()` on each non-null student |
| `printAverageDaysInCourse(id)` | Find student, print average of 3 day values |
| `printInvalidEmails()` | Print emails missing '@', missing '.', or containing ' ' |
| `printByDegreeProgram(dp)` | Print only students with matching degree program |
| `getStudentAt(index)` | Return pointer at index (for testing) |

---

## This IS the WGU Project

The Roster class in this lab maps almost directly to the WGU C867 Roster class. The main differences in the full project:

- You will split code into separate `.h` and `.cpp` files
- You will parse student data from comma-separated strings
- You will have a `main()` that demonstrates all functionality

But the **core logic** -- managing an array of Student pointers with new/delete -- is exactly what you are practicing here.

---

## Compilation

```bash
g++ -Wall -Wextra -std=c++17 -o TestRunner.exe TestRunner.cpp
./TestRunner.exe
```

The TestRunner includes Lab.cpp automatically. Only compile TestRunner.cpp.
