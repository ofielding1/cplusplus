#include <iostream>
#include <string>
#include <vector>

// ================================================================
// Lab 9: References
// ================================================================
// A reference is an ALIAS - another name for an existing variable.
// References are simpler and safer than pointers for many tasks.
//
// KEY SYNTAX:
//   int x = 42;
//   int& ref = x;   // ref IS x (another name for the same variable)
//   ref = 99;        // x is now 99!
//
// REFERENCES vs POINTERS:
//   Reference:                    Pointer:
//   - Must be initialized         - Can be uninitialized
//   - Cannot be null               - Can be nullptr
//   - Cannot be reassigned         - Can point to different things
//   - No special syntax to use     - Must dereference with *
//   - Safer                        - More flexible
//
// WHEN TO USE WHICH:
//   References: Function parameters (most common), return values
//   Pointers:   Dynamic memory, optional values, arrays
//
// THREE WAYS TO PASS PARAMETERS:
//   void byValue(int x);           // COPY - can't modify original
//   void byPointer(int* x);        // ADDRESS - modify with *x
//   void byReference(int& x);      // ALIAS - modify directly
//
// JAVA COMPARISON:
//   Java objects are always passed by reference (sort of).
//   C++ gives you the choice: value, pointer, or reference.
//   C++ references are like Java object references but for ANY type.
// ================================================================

// ============================================================
// TODO 1: tripleValue
// ============================================================
// Multiply the given integer by 3, modifying it in place.
//
// Examples:
//   int x = 5;
//   tripleValue(x);
//   // x is now 15
//
//   int y = -3;
//   tripleValue(y);
//   // y is now -9
//
//   int z = 0;
//   tripleValue(z);
//   // z is still 0
//
// KEY CONCEPT:
//   Because the parameter is int& (reference), modifying it
//   inside the function modifies the CALLER'S variable.
//
//   Compare:
//     void byValue(int x)  { x *= 3; }    // Useless! Modifies copy
//     void byRef(int& x)   { x *= 3; }    // Modifies original!
//
// Hint: Just multiply the parameter by 3. The & does the magic.
//
// Return type: void
// Parameter: int& value
// Write the ENTIRE function below:
void tripleValue(int& value) {
    value *= 3;
}


// ============================================================
// TODO 2: swapValues
// ============================================================
// Swap two integers using references.
// Compare this to swapViaPointers from Lab 6!
//
// Examples:
//   int a = 10, b = 20;
//   swapValues(a, b);
//   // a == 20, b == 10
//
// WHY REFERENCES ARE NICER:
//   With pointers:             With references:
//   void swap(int* a, int* b)  void swap(int& a, int& b)
//   { int t = *a;              { int t = a;
//     *a = *b;                   a = b;
//     *b = t; }                  b = t; }
//
//   // Calling:                // Calling:
//   swap(&x, &y);             swap(x, y);  // Cleaner!
//
// Hint: Same logic as pointer swap, but no * needed.
//       temp = a; a = b; b = temp;
//
// Return type: void
// Parameters: int& a, int& b
// Write the ENTIRE function below:
void swapValues(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}


// ============================================================
// TODO 3: clampValue
// ============================================================
// Clamp a value to be within [min, max] range.
// If value < min, set it to min.
// If value > max, set it to max.
// Otherwise, leave it unchanged.
//
// Examples:
//   int x = 15;
//   clampValue(x, 0, 10);
//   // x is now 10 (was above max)
//
//   int y = -5;
//   clampValue(y, 0, 10);
//   // y is now 0 (was below min)
//
//   int z = 5;
//   clampValue(z, 0, 10);
//   // z is still 5 (already in range)
//
//   int w = 0;
//   clampValue(w, 0, 10);
//   // w is still 0 (at min boundary, that's fine)
//
// Hint: Two simple if statements. Because value is a reference,
//       assigning to it modifies the caller's variable.
//
// Return type: void
// Parameters: int& value, int min, int max
// Write the ENTIRE function below:
void clampValue(int& value, int min, int max) {
    if(value > max) {
        value = max;
    }
    if(value < min){
        value = min;
    }
}



// ============================================================
// TODO 4: splitIntoParts
// ============================================================
// Given a total and divisor, calculate quotient and remainder.
// Store results in the output reference parameters.
// Return true if division is valid, false if divisor is 0.
//
// Examples:
//   int q, r;
//   splitIntoParts(17, 5, q, r);
//   // Returns true, q == 3, r == 2  (17 / 5 = 3 remainder 2)
//
//   splitIntoParts(10, 3, q, r);
//   // Returns true, q == 3, r == 1  (10 / 3 = 3 remainder 1)
//
//   splitIntoParts(10, 0, q, r);
//   // Returns false (division by zero!), q and r unchanged
//
//   splitIntoParts(0, 5, q, r);
//   // Returns true, q == 0, r == 0  (0 / 5 = 0 remainder 0)
//
// KEY CONCEPT: Output Parameters via References
//   When a function needs to "return" multiple values, one pattern
//   is to use reference parameters as outputs:
//
//   bool divide(int a, int b, int& quotient, int& remainder) {
//       if (b == 0) return false;
//       quotient = a / b;
//       remainder = a % b;
//       return true;
//   }
//
//   This is similar to Lab 7's output pointers, but with cleaner syntax.
//
// Hint: Check for divisor == 0 first (return false).
//       Use / for quotient, % for remainder.
//       Assign to the reference parameters.
//
// Return type: bool
// Parameters: int total, int divisor, int& quotient, int& remainder
// Write the ENTIRE function below:
bool splitIntoParts(int total, int divisor, int& quotient, int& remainder) {
    if(divisor == 0) {
        return false;
    }
    quotient = total / divisor;
    remainder = total % divisor;
    return true;
}

// ============================================================
// TODO 5: findLargest
// ============================================================
// Return a REFERENCE to the largest element in a vector.
// The caller can then modify that element through the reference!
//
// Examples:
//   std::vector<int> v = {3, 7, 2, 9, 4};
//   int& largest = findLargest(v);
//   // largest == 9
//   // largest IS v[3] (same memory!)
//
//   largest = 0;
//   // v is now {3, 7, 2, 0, 4} - we modified the vector through the ref!
//
//   std::vector<int> v2 = {42};
//   int& only = findLargest(v2);
//   // only == 42
//
// KEY CONCEPT: Returning References
//   A function can return a reference, giving the caller direct
//   access to an element. This is powerful but dangerous:
//   - SAFE: Return reference to element in container (vector, array)
//   - UNSAFE: Return reference to local variable (destroyed after return!)
//
//   int& bad() {
//       int x = 42;
//       return x;  // DANGER! x is destroyed when function ends!
//   }
//
// IMPORTANT: Assume the vector is NOT empty.
//
// Hint: Track the index of the largest element.
//       Return vec[maxIndex] (which is a reference because vec is non-const).
//
// Return type: int&
// Parameter: std::vector<int>& vec
// Write the ENTIRE function below:
int& findLargest(std::vector<int>& vec){
    int largest = vec.at(0);
    size_t largestIdx = 0;
    for(size_t i = 0; i < vec.size(); i++){
        if(vec.at(i) > largest){
            largest = vec.at(i);
            largestIdx = i;
        }
    }
    return vec.at(largestIdx);

}


// ============================================================
// TODO 6: normalizeToSum
// ============================================================
// Divide all elements in a double vector by their total sum.
// After this, all elements should sum to 1.0 (approximately).
// If the sum is 0, don't modify anything (avoid division by zero).
//
// Examples:
//   std::vector<double> v = {2.0, 3.0, 5.0};
//   normalizeToSum(v);
//   // v is now {0.2, 0.3, 0.5} (sum = 10, each divided by 10)
//
//   std::vector<double> v2 = {1.0, 1.0, 1.0, 1.0};
//   normalizeToSum(v2);
//   // v2 is now {0.25, 0.25, 0.25, 0.25}
//
//   std::vector<double> v3 = {0.0, 0.0};
//   normalizeToSum(v3);
//   // v3 unchanged (sum is 0, can't divide)
//
//   std::vector<double> v4 = {};
//   normalizeToSum(v4);
//   // v4 unchanged (empty)
//
// KEY CONCEPT:
//   Because we take the vector by reference (std::vector<double>&),
//   we modify the ORIGINAL vector, not a copy.
//
// Hint: First calculate the total sum. Check if it's 0.
//       Then loop through and divide each element by the sum.
//
// Return type: void
// Parameter: std::vector<double>& vec
// Write the ENTIRE function below:
void normalizeToSum(std::vector<double>& vec){
    double totalSum = 0;
    for(double i : vec) {
        totalSum += i;
    }
    if(totalSum == 0) {
        return;
    }
    for(double& i : vec) {
        i = i / totalSum;
    }

}

// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 9: References ===" << std::endl;
    std::cout << std::endl;

    // Test tripleValue
    std::cout << "--- tripleValue ---" << std::endl;
    int tv = 5;
    tripleValue(tv);
    std::cout << "tripleValue(5): " << tv << " (expected: 15)" << std::endl;

    // Test swapValues
    std::cout << "--- swapValues ---" << std::endl;
    int sa = 10, sb = 20;
    swapValues(sa, sb);
    std::cout << "After swap: a=" << sa << ", b=" << sb << " (expected: 20, 10)" << std::endl;

    // Test clampValue
    std::cout << "--- clampValue ---" << std::endl;
    int cv = 15;
    clampValue(cv, 0, 10);
    std::cout << "clamp(15, 0, 10): " << cv << " (expected: 10)" << std::endl;

    // Test splitIntoParts
    std::cout << "--- splitIntoParts ---" << std::endl;
    int q, r;
    bool ok = splitIntoParts(17, 5, q, r);
    std::cout << "17 / 5 = " << q << " remainder " << r << " (expected: 3 r 2, ok=" << ok << ")" << std::endl;

    // Test findLargest
    std::cout << "--- findLargest ---" << std::endl;
    std::vector<int> vec = {3, 7, 2, 9, 4};
    int& big = findLargest(vec);
    std::cout << "largest in {3,7,2,9,4}: " << big << " (expected: 9)" << std::endl;

    // Test normalizeToSum
    std::cout << "--- normalizeToSum ---" << std::endl;
    std::vector<double> dv = {2.0, 3.0, 5.0};
    normalizeToSum(dv);
    std::cout << "normalized {2,3,5}: ";
    for (double d : dv) std::cout << d << " ";
    std::cout << "(expected: 0.2 0.3 0.5)" << std::endl;

    return 0;
}
#endif
