// ============================================================
// TODO 3: Implement all Calculator methods
// ============================================================
// Remember:
//   1. #include "Calculator.h" at the top
//   2. Use Calculator:: prefix for every method
//
// Implement:
//   Calculator::Calculator()            — set result = 0
//   Calculator::Calculator(double init) — set result = init
//   Calculator::add(double value)       — result += value
//   Calculator::subtract(double value)  — result -= value
//   Calculator::multiply(double value)  — result *= value
//   Calculator::divide(double value)    — if value != 0, result /= value
//   Calculator::getResult() const       — return result
//   Calculator::clear()                 — result = 0
//
// Write ALL implementations below:
#include "Calculator.h"
Calculator::Calculator() {
    result = 0;
}
Calculator::Calculator(double init) {
    result = init;
}
void Calculator::add(double value) {
    result += value;
}
void Calculator::subtract(double value) {
    result -= value;
}
void Calculator::multiply(double value) {
    result *= value;
}
void Calculator::divide(double value) {
    if(value != 0) {
        result /= value;
    }
}

double Calculator::getResult() const {
    return result;
}
void Calculator::clear() {
    result = 0;
}