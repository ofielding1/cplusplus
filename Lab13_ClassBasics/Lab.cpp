#include <iostream>
#include <string>

// ============================================================
// TODO 1: Rectangle class
// ============================================================
// Create a class called Rectangle with:
//
// Private members:
//   double width
//   double height
//
// Public members:
//   Rectangle()               — default constructor, set width=1, height=1
//   Rectangle(double w, double h) — parameterized constructor
//   double getArea() const    — returns width * height
//   double getPerimeter() const — returns 2 * (width + height)
//   bool isSquare() const     — returns true if width == height
//
// Java comparison:
//   In Java:  public class Rectangle { private double width; ... }
//   In C++:   class Rectangle { private: double width; ... };
//
//   Notice: private/public are BLOCKS (with colon), not per-variable.
//   Don't forget the semicolon after the closing brace!
//
// Hint:
//   class Rectangle {
//   private:
//       // member variables here
//   public:
//       // constructors and methods here
//   };
//
// Write the ENTIRE class below:

class Rectangle {
    private:
        double width;
        double height;
    public:
        Rectangle() {
            width = 1;
            height = 1;
        }
        Rectangle(double width, double height){
            this->width = width;
            this->height = height;
        }
        double getArea() const;
        double getPerimeter() const;
        bool isSquare() const;
};
double Rectangle::getArea() const {
    return width * height;
}
double Rectangle::getPerimeter() const {
    return (width + height) * 2;
}
bool Rectangle::isSquare() const {
    return width == height;
}

// ============================================================
// TODO 2: Counter class
// ============================================================
// Create a class called Counter with:
//
// Private members:
//   int count
//
// Public members:
//   Counter()              — default constructor, set count=0
//   Counter(int startValue) — parameterized constructor
//   void increment()       — add 1 to count
//   void decrement()       — subtract 1, but DON'T go below 0
//   int getCount() const   — return current count
//   void reset()           — set count back to 0
//
// Java comparison:
//   Same as Java, but note `const` after getCount().
//   `const` means "this method promises not to change the object."
//   Java doesn't have this — it's a C++ safety feature.
//
// Hint for decrement:
//   if (count > 0) count--;
//
// Write the ENTIRE class below:
class Counter{
    private:
        int count;
    public:
        Counter(){
            count = 0;
        }
        Counter(int count){
            this->count = count;
        }
        void increment();
        void decrement();
        int getCount() const;
        void reset();
};
void Counter::increment(){
    count++;
}
void Counter::decrement(){
    if(count > 0){
        count--;
    }
}
int Counter::getCount() const{
    return count;
}
void Counter::reset(){
    count = 0;
}


// ============================================================
// TODO 3: BankAccount class
// ============================================================
// Create a class called BankAccount with:
//
// Private members:
//   std::string ownerName
//   double balance
//
// Public members:
//   BankAccount(std::string name, double initialBalance)
//       — if initialBalance < 0, set balance to 0 instead
//   ~BankAccount()          — destructor (can be empty for now)
//   void deposit(double amount)  — add to balance (ignore if amount <= 0)
//   bool withdraw(double amount) — subtract from balance
//       — return false if amount <= 0 or amount > balance
//       — return true and subtract if valid
//   double getBalance() const
//   std::string getOwnerName() const
//
// Java comparison:
//   ~BankAccount() is the DESTRUCTOR. Java doesn't have this!
//   In Java, the garbage collector cleans up. In C++, YOU do it.
//   For now the destructor can be empty {}, but you'll use them
//   in the WGU project to delete allocated memory.
//
// Hint for the destructor:
//   ~BankAccount() { }  // nothing to clean up yet
//
// Write the ENTIRE class below:
class BankAccount {
    private:
        std::string ownerName;
        double balance;
    public:
        BankAccount(std::string ownerName, double initialBalance){
            this->ownerName = ownerName;
            if(initialBalance < 0) {
                balance = 0;
            } else {
                balance = initialBalance;
            }

        }
        ~BankAccount();
        void deposit(double amount);
        bool withdraw(double amount);
        double getBalance() const;
        std::string getOwnerName() const;

};
void BankAccount::deposit(double amount) {
    if(amount > 0){
        balance += amount;
    }
}
bool BankAccount::withdraw(double amount) {
    if(amount <= 0) return false;
    if(balance >= amount) {
        balance -= amount;
        return true;
    }
    return false;
}
double BankAccount::getBalance() const {
    return balance;
}
std::string BankAccount::getOwnerName() const {
    return ownerName;
}
BankAccount::~BankAccount() {}


// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 13: Class Basics ===" << std::endl;

    // Test Rectangle
    std::cout << "\n--- Rectangle ---" << std::endl;
    Rectangle r1;
    std::cout << "Default: area=" << r1.getArea()
              << ", perimeter=" << r1.getPerimeter()
              << ", isSquare=" << r1.isSquare() << std::endl;
    Rectangle r2(5, 3);
    std::cout << "5x3: area=" << r2.getArea()
              << ", perimeter=" << r2.getPerimeter()
              << ", isSquare=" << r2.isSquare() << std::endl;

    // Test Counter
    std::cout << "\n--- Counter ---" << std::endl;
    Counter c;
    c.increment();
    c.increment();
    c.increment();
    std::cout << "After 3 increments: " << c.getCount() << std::endl;
    c.decrement();
    std::cout << "After decrement: " << c.getCount() << std::endl;
    c.reset();
    std::cout << "After reset: " << c.getCount() << std::endl;

    // Test BankAccount
    std::cout << "\n--- BankAccount ---" << std::endl;
    BankAccount acct("Alice", 100.0);
    std::cout << acct.getOwnerName() << ": $" << acct.getBalance() << std::endl;
    acct.deposit(50);
    std::cout << "After deposit 50: $" << acct.getBalance() << std::endl;
    bool ok = acct.withdraw(30);
    std::cout << "Withdraw 30 (ok=" << ok << "): $" << acct.getBalance() << std::endl;
    bool fail = acct.withdraw(500);
    std::cout << "Withdraw 500 (ok=" << fail << "): $" << acct.getBalance() << std::endl;
    return 0;
}
#endif
