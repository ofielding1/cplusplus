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
Animal::Animal() {
    name = "Unknown";
    sound = "...";
    age = 0;
}
// 2. Parameterized constructor: Animal::Animal(string, string, int)
//    — set all three members. If age < 0, set to 0.
//    — hint: use this-> to disambiguate parameter from member
Animal::Animal(std::string name, std::string sound, int age) {
    this->name = name;
    this->sound = sound;
    if(age < 0) { 
        this->age = 0;
    } else {
        this->age = age;
    }
}
//
// 3. Getters: getName(), getSound(), getAge()
//    — each returns the corresponding member variable
std::string Animal::getName() const {
    return name;
}
std::string Animal::getSound() const {
    return sound;
}
int Animal::getAge() const {
    return age;
}
//
// 4. Setters: setName(), setSound(), setAge()
//    — setAge: if age < 0, don't change
void Animal::setName(std::string name) {
    this->name = name;
}
void Animal::setSound(std::string sound) {
    this->sound = sound;
}
void Animal::setAge(int age) {
    if(age >= 0) {
        this->age = age;
    }
}
//
// 5. print()
//    — format: Name: Buddy	Sound: Woof	Age: 3
//    — use \t for tabs, end with std::endl
void Animal::print() const {
    std::cout << "Name: " << name << "\t" << "Sound: " << sound << "\t" << "Age: " << age << std::endl;
}
//
// 6. speak()
//    — return "name says sound!" (e.g., "Buddy says Woof!")
//    — hint: return name + " says " + sound + "!";
std::string Animal::speak() const {
    return name + " says " + sound + "!";
}
//
// Java comparison:
//   In Java, methods are inside the class body.
//   In C++, the .h file says WHAT methods exist,
//   and the .cpp file says HOW they work.
//   The Animal:: prefix tells the compiler which class the method belongs to.
//
// Write ALL method implementations below:
