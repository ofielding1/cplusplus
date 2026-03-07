#include "Animal.h"
#include <iostream>

// ============================================================
// TODO 1: Implement all Animal methods
// ============================================================
// The class is DECLARED in Animal.h. You implement it HERE.
//
// Every method must use the Animal:: prefix:
//   std::string Animal::getName() const { return name; }
//
// Implement these methods:
//
// 1. Default constructor: Animal::Animal()
//    — set name = "Unknown", sound = "...", age = 0
//
// 2. Parameterized constructor: Animal::Animal(string, string, int)
//    — set all three members. If age < 0, set to 0.
//    — hint: use this-> to disambiguate parameter from member
//
// 3. Getters: getName(), getSound(), getAge()
//    — each returns the corresponding member variable
//
// 4. Setters: setName(), setSound(), setAge()
//    — setAge: if age < 0, don't change
//
// 5. print()
//    — format: Name: Buddy	Sound: Woof	Age: 3
//    — use \t for tabs, end with std::endl
//
// 6. speak()
//    — return "name says sound!" (e.g., "Buddy says Woof!")
//    — hint: return name + " says " + sound + "!";
//
// Java comparison:
//   In Java, methods are inside the class body.
//   In C++, the .h file says WHAT methods exist,
//   and the .cpp file says HOW they work.
//   The Animal:: prefix tells the compiler which class the method belongs to.
//
// Write ALL method implementations below:
