#ifndef ANIMAL_H
#define ANIMAL_H

#include <string>

// ============================================================
// Animal class — DECLARATION (provided for you)
// ============================================================
// Study this file! This is the pattern you'll use for Calculator.h
// and for the WGU project (student.h, roster.h).
//
// Notice:
//   - Include guard (#ifndef / #define / #endif)
//   - Only DECLARATIONS — no method bodies (just semicolons)
//   - #include <string> because we use std::string
// ============================================================

class Animal {
private:
    std::string name;
    std::string sound;
    int age;

public:
    // Constructors
    Animal();
    Animal(std::string name, std::string sound, int age);

    // Getters
    std::string getName() const;
    std::string getSound() const;
    int getAge() const;

    // Setters
    void setName(std::string name);
    void setSound(std::string sound);
    void setAge(int age);

    // Other
    void print() const;
    std::string speak() const;  // returns "name says sound!"
};

#endif
