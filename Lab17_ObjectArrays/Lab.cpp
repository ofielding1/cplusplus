// Lab 17: Object Arrays & the Roster Pattern
// Practice managing an array of object pointers with new/delete.
//
// You already know: classes, constructors, destructors, pointers, new/delete.
// Now you combine them all: an array of POINTERS to objects on the heap.
//
// In Java:   ArrayList<Student> roster = new ArrayList<>();
// In C++:    Student* classRosterArray[5];  // YOU manage the memory!

#include <iostream>
#include <string>
#include <sstream>

// ============================================================
// PROVIDED: DegreeProgram enum and helper (already implemented)
// ============================================================

enum class DegreeProgram { SECURITY, NETWORK, SOFTWARE };

std::string degreeProgramToString(DegreeProgram dp) {
    switch(dp) {
        case DegreeProgram::SECURITY: return "SECURITY";
        case DegreeProgram::NETWORK: return "NETWORK";
        case DegreeProgram::SOFTWARE: return "SOFTWARE";
        default: return "UNKNOWN";
    }
}

// ============================================================
// PROVIDED: Student class (fully implemented)
// ============================================================

class Student {
private:
    std::string studentID;
    std::string firstName;
    std::string lastName;
    std::string email;
    int age;
    int daysInCourse[3];
    DegreeProgram degreeProgram;

public:
    // Default constructor
    Student() : studentID(""), firstName(""), lastName(""), email(""), age(0),
                daysInCourse{0, 0, 0}, degreeProgram(DegreeProgram::SOFTWARE) {}

    // Parameterized constructor
    Student(std::string id, std::string first, std::string last, std::string em,
            int a, int d1, int d2, int d3, DegreeProgram dp)
        : studentID(id), firstName(first), lastName(last), email(em), age(a),
          daysInCourse{d1, d2, d3}, degreeProgram(dp) {}

    // Getters
    std::string getStudentID() const { return studentID; }
    std::string getFirstName() const { return firstName; }
    std::string getLastName() const { return lastName; }
    std::string getEmail() const { return email; }
    int getAge() const { return age; }
    int getDaysInCourse(int index) const {
        if (index >= 0 && index < 3) return daysInCourse[index];
        return -1;
    }
    DegreeProgram getDegreeProgram() const { return degreeProgram; }

    // Print student info (tab-separated)
    void print() const {
        std::cout << studentID << "\t"
                  << "First Name: " << firstName << "\t"
                  << "Last Name: " << lastName << "\t"
                  << "Email: " << email << "\t"
                  << "Age: " << age << "\t"
                  << "daysInCourse: {" << daysInCourse[0] << ", "
                  << daysInCourse[1] << ", " << daysInCourse[2] << "}\t"
                  << "Degree Program: " << degreeProgramToString(degreeProgram)
                  << std::endl;
    }
};

// ============================================================
// TODO: Implement the Roster class
// ============================================================
//
// This class manages an array of Student POINTERS.
//
// Java comparison:
//   Java:  ArrayList<Student> list;     // Java manages memory
//   C++:   Student* array[5];           // YOU manage memory with new/delete
//
// Key rules:
//   1. Create students with:  new Student(...)
//   2. Delete students with:  delete pointer;
//   3. After delete, set to:  pointer = nullptr;
//   4. Destructor must clean up ALL remaining students

class Roster {
private:
    Student* classRosterArray[5];  // Fixed-size array of 5 Student pointers
    int lastIndex;                  // Index of last added student (-1 = empty)

public:
    // ---- Constructor ----
    // TODO: Initialize ALL 5 pointers to nullptr, set lastIndex to -1
    //
    // Hint: In Java, an ArrayList starts empty automatically.
    //       In C++, uninitialized pointers contain GARBAGE values.
    //       You must explicitly set each one to nullptr.
    Roster() {
        for(int i = 0; i < 5; i++) {
            classRosterArray[i] = nullptr;
        }
        lastIndex = -1;
    }

    // ---- Destructor ----
    // TODO: Loop through ALL 5 slots. If a pointer is not nullptr,
    //       delete it and set it to nullptr.
    //
    // Hint: This is like Java's close() or cleanup — but MANDATORY.
    //       If you skip this, you get a memory leak!
    //
    //   for each slot:
    //       if (classRosterArray[i] != nullptr)
    //           delete classRosterArray[i];
    //           classRosterArray[i] = nullptr;
    ~Roster() {
        for(int i = 0; i < 5; i++){
            if(classRosterArray[i] != nullptr){
                delete classRosterArray[i];
                classRosterArray[i] = nullptr;
            }
        }
    }

    // ---- add() ----
    // TODO: Create a NEW Student object on the heap with the given parameters.
    //       Store the pointer in classRosterArray[++lastIndex].
    //
    // Java equivalent:
    //   roster.add(new Student(id, first, last, ...));
    //
    // C++ version:
    //   lastIndex++;
    //   classRosterArray[lastIndex] = new Student(id, first, last, ...);
    //
    // Note: This signature takes individual fields (not a Student object).
    void add(std::string studentID, std::string firstName, std::string lastName,
             std::string emailAddress, int age, int daysInCourse1, int daysInCourse2,
             int daysInCourse3, DegreeProgram degreeProgram) {
        // TODO: Your code here
        lastIndex++; 
        classRosterArray[lastIndex] = new Student(studentID, firstName, lastName, emailAddress, age, daysInCourse1, daysInCourse2, daysInCourse3, degreeProgram);
    }

    // ---- remove() ----
    // TODO: Find the student with the matching studentID.
    //       If found: delete the student, set that slot to nullptr.
    //       If NOT found: print "Student with ID [id] not found."
    //
    // Hint: Loop through all 5 slots. Check if pointer is not nullptr
    //       AND if that student's ID matches.
    //
    // Java equivalent:
    //   for (Student s : list) {
    //       if (s.getID().equals(id)) { list.remove(s); return; }
    //   }
    //
    // C++ difference: You must DELETE the object before removing the pointer!
    //   delete classRosterArray[i];
    //   classRosterArray[i] = nullptr;
    void remove(std::string studentID) {
        bool foundStudent = false;
        for(int i = 0; i < 5; i++) {
            if(classRosterArray[i] != nullptr &&
                 classRosterArray[i]->getStudentID() == studentID){
                    foundStudent = true;
                    delete classRosterArray[i];
                    classRosterArray[i] = nullptr;
            } 
        }
        if(!foundStudent) std::cout << "Student with ID " << studentID << " not found.";
    }

    // ---- printAll() ----
    // TODO: Loop through all 5 slots. If pointer is not nullptr,
    //       call that student's print() method.
    //
    // Hint: Always check for nullptr before using a pointer!
    //       if (classRosterArray[i] != nullptr)
    //           classRosterArray[i]->print();
    void printAll() const {
        for(int i = 0; i < 5; i++)
            if(classRosterArray[i] != nullptr) classRosterArray[i]->print();
    }

    // ---- printAverageDaysInCourse() ----
    // TODO: Find the student with the matching ID.
    //       Calculate the average of their 3 daysInCourse values.
    //       Print: "Student [id] average days in course: [avg]"
    //
    // Hint: average = (day1 + day2 + day3) / 3
    //       Use getDaysInCourse(0), getDaysInCourse(1), getDaysInCourse(2)
    //
    // If student not found, print: "Student with ID [id] not found."
    void printAverageDaysInCourse(std::string studentID) const {
        bool foundStudent = false;
        int average = 0;
        for(int i = 0; i < 5; i++) {
            if(classRosterArray[i] != nullptr &&
                 classRosterArray[i]->getStudentID() == studentID){
                    foundStudent = true;
                    average = (classRosterArray[i]->getDaysInCourse(0) 
                            + classRosterArray[i]->getDaysInCourse(1)
                            + classRosterArray[i]->getDaysInCourse(2)) / 3;
                 }
        }
        if(!foundStudent) std::cout << "Student with ID " << studentID << " not found." << std::endl;
        if(foundStudent) std::cout << "Student " << studentID << " average days in course: " << average << std::endl;
        
    }
    // ---- printInvalidEmails() ----
    // TODO: Loop through all students. An email is INVALID if:
    //       - It does NOT contain '@'
    //       - It does NOT contain '.'
    //       - It DOES contain ' ' (a space)
    //       Print each invalid email on its own line.
    //
    // Hint: Use std::string::find() — it returns std::string::npos if not found.
    //       email.find('@') == std::string::npos  means no '@' found
    //       email.find(' ') != std::string::npos  means space was found
    void printInvalidEmails() const {
    size_t findAt;
    size_t findPeriod;
    size_t findSpace;
    for(int i = 0; i < 5; i++) {
        if(classRosterArray[i] != nullptr) {
            findAt = classRosterArray[i]->getEmail().find('@');
            findPeriod = classRosterArray[i]->getEmail().find('.');
            findSpace = classRosterArray[i]->getEmail().find(' ');

            if(findAt == std::string::npos || findPeriod == std::string::npos || findSpace != std::string::npos) {
                std::cout << classRosterArray[i]->getEmail() << std::endl;
            }
        }
    }
}

    // ---- printByDegreeProgram() ----
    // TODO: Loop through all students. For each non-null student whose
    //       degreeProgram matches the parameter, call their print() method.
    //
    // Hint: Use getDegreeProgram() and compare with ==
    void printByDegreeProgram(DegreeProgram degreeProgram) const {
        for(int i = 0; i < 5; i++) {
            if(classRosterArray[i] != nullptr && classRosterArray[i]->getDegreeProgram() == degreeProgram) {
                classRosterArray[i]->print();
            }
        }
    }

    // ---- getStudentAt() ----
    // TODO: Return the Student pointer at the given index.
    //       If index is out of bounds (< 0 or >= 5), return nullptr.
    //       Otherwise return classRosterArray[index] (could be nullptr too).
    //
    // This method is mainly for testing purposes.
    Student* getStudentAt(int index) const {
        if(index < 0 || index >= 5) {
            return nullptr;
        }
        return classRosterArray[index];
    }
};

// ============================================================
// Main (runs when NOT testing)
// ============================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 17: Object Arrays & the Roster Pattern ===" << std::endl;
    std::cout << std::endl;

    // Create a roster and add some students
    Roster roster;

    roster.add("A1", "John", "Smith", "John1989@gmail.com",
               20, 30, 35, 40, DegreeProgram::SECURITY);
    roster.add("A2", "Suzan", "Erickson", "Erickson_1990@gmailcom",
               19, 50, 30, 40, DegreeProgram::NETWORK);
    roster.add("A3", "Jack", "Napoli", "The dog@email.com",
               22, 20, 40, 33, DegreeProgram::SOFTWARE);

    std::cout << "--- All Students ---" << std::endl;
    roster.printAll();

    std::cout << std::endl;
    std::cout << "--- Invalid Emails ---" << std::endl;
    roster.printInvalidEmails();

    std::cout << std::endl;
    std::cout << "--- Average Days for A1 ---" << std::endl;
    roster.printAverageDaysInCourse("A1");

    std::cout << std::endl;
    std::cout << "--- SOFTWARE Students ---" << std::endl;
    roster.printByDegreeProgram(DegreeProgram::SOFTWARE);

    std::cout << std::endl;
    std::cout << "--- Remove A1 ---" << std::endl;
    roster.remove("A1");

    std::cout << std::endl;
    std::cout << "--- All Students (after remove) ---" << std::endl;
    roster.printAll();

    std::cout << std::endl;
    std::cout << "--- Try to remove A1 again ---" << std::endl;
    roster.remove("A1");

    return 0;
}
#endif
