// ============================================================
// TODO 2: Write the Calculator class HEADER
// ============================================================
// This is YOUR first header file from scratch!
//
// Follow the pattern you saw in Animal.h:
//   1. Include guard: #ifndef CALCULATOR_H / #define CALCULATOR_H / #endif
//   2. Any #includes you need (do you need <string>? probably not)
//   3. Class declaration with private/public sections
//   4. Only DECLARATIONS — no method bodies!
//
// Class Calculator:
//   Private:
//     double result  (stores running calculation result)
//
//   Public:
//     Calculator()                — default constructor
//     Calculator(double initial)  — parameterized constructor
//     void add(double value)
//     void subtract(double value)
//     void multiply(double value)
//     void divide(double value)   — do nothing if value == 0
//     double getResult() const
//     void clear()                — reset result to 0
//
// Hint: Look at Animal.h — same pattern, different class name!
//
// Write the ENTIRE header file below (including include guard):
#ifndef CALCULATOR_h
#define CALCULATOR_h
class Calculator{
    private:
        double result;
    public: 
        Calculator();
        Calculator(double initial);
        void add(double value);
        void subtract(double value);
        void multiply(double value);
        void divide(double value);
        double getResult() const;
        void clear();
};
#endif
