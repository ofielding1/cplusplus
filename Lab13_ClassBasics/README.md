# Lab 13: Class Basics

**Phase 3: Object-Oriented Programming**

---

## Overview

Time to turn structs into classes! In Phase 2 you used `struct DynamicArray` with free functions. Now you'll learn `class` — the foundation of OOP in C++.

---

## Class vs Struct

In C++, `struct` and `class` are almost identical. The ONLY difference is default access:

```cpp
struct Point {          class Point {
    int x;    // public      int x;    // private!
    int y;    // public      int y;    // private!
};                      };
```

By convention: use `struct` for plain data, `class` for objects with behavior.

---

## Java Comparison

```java
// Java
public class Rectangle {
    private double width;
    private double height;

    public Rectangle(double w, double h) {
        this.width = w;
        this.height = h;
    }

    public double getArea() {
        return width * height;
    }
}

// Usage
Rectangle r = new Rectangle(5, 3);  // always on heap
```

```cpp
// C++
class Rectangle {
private:
    double width;
    double height;

public:
    Rectangle(double w, double h) {
        width = w;
        height = h;
    }

    double getArea() const {
        return width * height;
    }
};  // <-- semicolon required!

// Usage
Rectangle r(5, 3);           // on the stack (no 'new')
Rectangle* rp = new Rectangle(5, 3);  // on the heap
```

### Key Differences from Java
- `private:` and `public:` are **blocks**, not per-variable
- Class definition ends with **semicolon** `;`
- Objects can live on the **stack** (no `new` needed)
- `const` after method name = "this method won't modify the object"
- C++ has **destructors** (Java uses garbage collection instead)

---

## Constructors

```cpp
class Counter {
private:
    int count;

public:
    // Default constructor (no parameters)
    Counter() {
        count = 0;
    }

    // Parameterized constructor
    Counter(int startValue) {
        count = startValue;
    }
};

// Usage:
Counter c1;        // calls default constructor
Counter c2(10);    // calls parameterized constructor
```

In Java you'd write `Counter c1 = new Counter();` — in C++ on the stack, just `Counter c1;`.

---

## Destructors

Java has garbage collection. C++ has destructors — called automatically when an object is destroyed:

```cpp
class MyClass {
public:
    MyClass() {
        std::cout << "Created!" << std::endl;
    }

    ~MyClass() {  // destructor: tilde + class name
        std::cout << "Destroyed!" << std::endl;
    }
};

{
    MyClass obj;        // prints "Created!"
}                       // prints "Destroyed!" (goes out of scope)
```

Destructors are where you free resources (memory, files, etc.). You'll use these heavily in later projects.

---

## The `this` Pointer

Just like Java's `this`, C++ has `this` — but it's a **pointer**, so you use `->`:

```cpp
class Dog {
private:
    std::string name;
public:
    Dog(std::string name) {
        this->name = name;  // this->name is the member, name is the parameter
    }
};
```

---

## Member Functions: Inside vs Outside

You can define methods inside the class or outside with `ClassName::`:

```cpp
class Circle {
private:
    double radius;
public:
    // Defined INSIDE (inline)
    Circle(double r) { radius = r; }

    // Declared here, defined OUTSIDE
    double getArea() const;
};

// Defined OUTSIDE with ClassName:: prefix
double Circle::getArea() const {
    return 3.14159 * radius * radius;
}
```

When splitting code into header/source files, you'll define methods outside the class in `.cpp` files.

---

## Your Tasks

Implement 3 classes in `Lab.cpp`:

1. **Rectangle** — width, height, area, perimeter, isSquare
2. **Counter** — increment, decrement (floor at 0), reset
3. **BankAccount** — deposit, withdraw, balance tracking

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Lab13_ClassBasics
g++ -Wall -Wextra -std=c++17 -o TestRunner.exe TestRunner.cpp
./TestRunner.exe
```

---

## Book Reference

"The C++ Programming Language" (4th Edition):
- Chapter 16: Classes
- Chapter 16.2.5: Constructors and Destructors
- Chapter 20.3: Access Control
