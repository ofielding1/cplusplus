# Lab 14: Getters, Setters & Encapsulation

**Phase 3: Object-Oriented Programming**

---

## Overview

The WGU rubric says: *"All external access to any instance variables of the Student class must be done using accessor and mutator functions."* This lab drills that exact pattern.

---

## The Encapsulation Pattern

Every member variable gets:
1. A **getter** (accessor) — reads the value, marked `const`
2. A **setter** (mutator) — writes the value, can validate

```cpp
class Student {
private:
    std::string name;   // ALWAYS private
    int age;            // ALWAYS private

public:
    // Getter: returns the value, const = won't modify object
    std::string getName() const { return name; }
    int getAge() const { return age; }

    // Setter: sets the value, can add validation
    void setName(std::string n) { name = n; }
    void setAge(int a) {
        if (a >= 0 && a <= 150) {  // validation!
            age = a;
        }
    }
};
```

---

## Java Comparison

This is basically the same as Java:

```java
// Java
public class Student {
    private String name;
    private int age;

    public String getName() { return name; }
    public void setName(String name) { this.name = name; }
    public int getAge() { return age; }
    public void setAge(int age) { this.age = age; }
}
```

```cpp
// C++ — very similar!
class Student {
private:
    std::string name;
    int age;
public:
    std::string getName() const { return name; }    // const!
    void setName(std::string name) { this->name = name; }
    int getAge() const { return age; }              // const!
    void setAge(int age) { this->age = age; }
};
```

Key difference: C++ getters use `const` — the compiler enforces read-only access.

---

## The print() Function

The WGU rubric requires a `print()` method with tab-separated output:

```
A1	First Name: John	Last Name: Smith	Age: 20
```

In C++:
```cpp
void print() const {
    std::cout << studentID << "\t"
              << "First Name: " << firstName << "\t"
              << "Last Name: " << lastName << "\t"
              << "Age: " << age << std::endl;
}
```

`\t` is a tab character, same as Java.

---

## Arrays as Member Variables

The WGU Student has `int daysInCourse[3]` — a fixed-size array member:

```cpp
class GradeBook {
private:
    int scores[3];  // fixed-size array

public:
    // Constructor: pass each element individually
    GradeBook(int s1, int s2, int s3) {
        scores[0] = s1;
        scores[1] = s2;
        scores[2] = s3;
    }

    // Getter for individual elements (bounds-checked)
    int getScore(int index) const {
        if (index >= 0 && index < 3) return scores[index];
        return -1;
    }
};
```

You can't pass a whole array to a constructor in C++ — pass each element separately.

---

## Your Tasks

Implement 3 classes in `Lab.cpp`:

1. **Person** — firstName, lastName, age with getters/setters and print()
2. **Product** — productID, name, price, quantity with validation and print()
3. **GradeBook** — studentName, scores[3] with average calculation and print()

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab14_GettersSetters
g++ -Wall -Wextra -std=c++17 -o TestRunner.exe TestRunner.cpp
./TestRunner.exe
```
