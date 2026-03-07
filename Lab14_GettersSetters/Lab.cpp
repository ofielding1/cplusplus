#include <iostream>
#include <string>
#include <sstream>

// ============================================================
// TODO 1: Person class
// ============================================================
// Create a class called Person with:
//
// Private members:
//   std::string firstName
//   std::string lastName
//   int age
//
// Public members:
//   Person(std::string first, std::string last, int age)
//       — constructor. If age < 0 or > 150, set to 0
//
//   Getters (all const):
//     std::string getFirstName() const
//     std::string getLastName() const
//     int getAge() const
//
//   Setters:
//     void setFirstName(std::string first)
//     void setLastName(std::string last)
//     void setAge(int age)  — if age < 0 or > 150, don't change
//
//   void print() const
//       — prints: First Name: John	Last Name: Smith	Age: 20
//       — use \t for tabs, end with std::endl
//
// Java comparison:
//   Almost identical to Java getters/setters!
//   The only difference: `const` after getter methods.
//
// Hint for print():
//   std::cout << "First Name: " << firstName << "\t"
//             << "Last Name: " << lastName << "\t"
//             << "Age: " << age << std::endl;
//
// Write the ENTIRE class below:


// ============================================================
// TODO 2: Product class
// ============================================================
// Create a class called Product with:
//
// Private members:
//   std::string productID
//   std::string name
//   double price
//   int quantity
//
// Public members:
//   Product(std::string id, std::string name, double price, int qty)
//       — if price < 0, set to 0. If qty < 0, set to 0.
//
//   Getters (all const):
//     std::string getProductID() const
//     std::string getName() const
//     double getPrice() const
//     int getQuantity() const
//
//   Setters:
//     void setProductID(std::string id)
//     void setName(std::string name)
//     void setPrice(double price)   — if < 0, don't change
//     void setQuantity(int qty)     — if < 0, don't change
//
//   double getTotalValue() const    — returns price * quantity
//
//   void print() const
//       — prints: ID: P001	Name: Widget	Price: $9.99	Qty: 5
//       — use \t for tabs
//
// Write the ENTIRE class below:


// ============================================================
// TODO 3: GradeBook class
// ============================================================
// Create a class called GradeBook with:
//
// Private members:
//   std::string studentName
//   int scores[3]     <-- fixed-size array of 3 ints
//
// Public members:
//   GradeBook(std::string name, int s1, int s2, int s3)
//       — set studentName and fill scores array
//       — scores should be clamped to 0-100 range
//
//   Getters:
//     std::string getStudentName() const
//     int getScore(int index) const  — return -1 if index out of bounds (not 0-2)
//
//   Setters:
//     void setStudentName(std::string name)
//     void setScore(int index, int value) — bounds check index (0-2),
//                                           clamp value to 0-100 range
//
//   double getAverage() const
//       — return average of 3 scores as double
//       — hint: (scores[0] + scores[1] + scores[2]) / 3.0
//       — use 3.0 not 3 to get floating-point division!
//
//   void print() const
//       — prints: Student: Alice	Scores: {90, 85, 92}	Average: 89
//       — average should be printed as int (cast to int)
//
// Java comparison:
//   In Java: int[] scores = new int[3]; (heap allocated)
//   In C++:  int scores[3]; (embedded in the object)
//   You can't assign arrays with = in C++. Set each element individually.
//
// Hint for print():
//   std::cout << "Student: " << studentName << "\t"
//             << "Scores: {" << scores[0] << ", " << scores[1]
//             << ", " << scores[2] << "}\t"
//             << "Average: " << (int)getAverage() << std::endl;
//
// Write the ENTIRE class below:


// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 14: Getters, Setters & Encapsulation ===" << std::endl;

    // Uncomment as you implement each class:

    // --- Person ---
    // Person p("John", "Smith", 20);
    // p.print();
    // p.setAge(25);
    // std::cout << "After setAge(25): " << p.getAge() << std::endl;
    // p.setAge(-5);
    // std::cout << "After setAge(-5): " << p.getAge() << " (should still be 25)" << std::endl;

    // --- Product ---
    // Product prod("P001", "Widget", 9.99, 5);
    // prod.print();
    // std::cout << "Total value: $" << prod.getTotalValue() << std::endl;

    // --- GradeBook ---
    // GradeBook gb("Alice", 90, 85, 92);
    // gb.print();
    // std::cout << "Score at index 1: " << gb.getScore(1) << std::endl;
    // std::cout << "Average: " << gb.getAverage() << std::endl;

    std::cout << "\nUncomment test code as you implement each class!" << std::endl;
    return 0;
}
#endif
