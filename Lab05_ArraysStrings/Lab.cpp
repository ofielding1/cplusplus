#include <iostream>
#include <string>
#include <array>
#include <vector>
#include <cstring>  // For C-string functions like strlen

// Lab 5: Arrays & Strings
//
// In this lab, you'll learn about C-style arrays, std::array,
// C-strings, and std::string. This is the final lab of Phase 1!

// ============================================================
// TODO 1: sumArray (C-style array)
// ============================================================
// Write a function that calculates the sum of a C-style array.
//
// C-style arrays "decay" to pointers when passed to functions,
// so you MUST also pass the size!
//
// Return type: int
// Parameters: int arr[], int size
//
// Write the ENTIRE function below (signature + body):
int sumArray(int arr[], int size){
    int sum = 0;
    for(int i = 0; i < size; i++){
        sum += arr[i];
    }
    return sum;
}


// ============================================================
// TODO 2: getFirst (std::array)
// ============================================================
// Write a function that returns the first element of a std::array.
//
// std::array is a modern, safer fixed-size array. It knows its size!
// Use const& to avoid copying the array.
//
// Return type: int
// Parameter: const std::array<int, 5>& arr
//
// Hint: Use arr[0] or arr.front()
// Write the ENTIRE function below (signature + body):
int getFirst(const std::array<int, 5>& arr){
    return arr[0];
}


// ============================================================
// TODO 3: countChar (C-string)
// ============================================================
// Write a function that counts how many times a character appears
// in a C-string (null-terminated char array).
//
// Return type: int
// Parameters: const char str[], char target
//
// Hint: Loop until you hit '\0' (the null terminator)
// Write the ENTIRE function below (signature + body):
int countChar(const char str[], char target){
    int count = 0;
    int i = 0;
    while(str[i] != '\0'){
        if (str[i] == target){
            count ++;
        }
        i++;
    }
    return count;
}



// ============================================================
// TODO 4: getStringLength
// ============================================================
// Write a function that returns the length of a std::string.
//
// Use const& because strings can be large!
//
// Return type: int
// Parameter: const std::string& str
//
// Hint: Use str.length() or str.size()
// Write the ENTIRE function below (signature + body):
int getStringLength(const std::string& str){
    return str.length();
}


// ============================================================
// TODO 5: concatenate
// ============================================================
// Write a function that concatenates two strings with a space between.
//
// Example: concatenate("Hello", "World") returns "Hello World"
//
// Return type: std::string
// Parameters: const std::string& a, const std::string& b
//
// Hint: Use the + operator to join strings
// Write the ENTIRE function below (signature + body):
std::string concatenate(const std::string& a, const std::string& b){
    return a + " " + b;
}



// ============================================================
// TODO 6: getSubstring
// ============================================================
// Write a function that extracts a substring from a string.
//
// Example: getSubstring("Hello World", 0, 5) returns "Hello"
//
// Return type: std::string
// Parameters: const std::string& str, int start, int length
//
// Hint: Use str.substr(start, length)
// Write the ENTIRE function below (signature + body):
std::string getSubstring(const std::string& str, int start, int length){
    return str.substr(start, length);
}



// ============================================================
// TODO 7: findPosition
// ============================================================
// Write a function that finds the position of a substring.
// Return -1 if not found.
//
// Example: findPosition("Hello World", "World") returns 6
// Example: findPosition("Hello World", "xyz") returns -1
//
// Return type: int
// Parameters: const std::string& str, const std::string& target
//
// Hint: Use str.find(target). It returns std::string::npos if not found.
// Cast the result to int (or check for npos and return -1)
// Write the ENTIRE function below (signature + body):
int findPosition(const std::string& str, const std::string& target){
    return int(str.find(target));
}



// ============================================================
// TODO 8: replaceFirst
// ============================================================
// Write a function that replaces the first occurrence of a substring.
//
// Example: replaceFirst("Hello World", "World", "C++") returns "Hello C++"
// If not found, return the original string unchanged.
//
// Return type: std::string
// Parameters: const std::string& str, const std::string& from, const std::string& to
//
// Hint:
//   1. Make a copy of str
//   2. Use find() to locate 'from'
//   3. Use replace(pos, from.length(), to) to replace
// Write the ENTIRE function below (signature + body):
std::string replaceFirst(const std::string& str, const std::string& from, const std::string& to){
     
    std::string copy = str;
    size_t pos = copy.find(from);
    if(pos == std::string::npos){
        return str;
    }
    copy.replace(pos, from.length(), to);
    return copy;

    

}


// ============================================================
// TODO 9: toUpperCase
// ============================================================
// Write a function that converts a string to uppercase.
//
// Example: toUpperCase("Hello") returns "HELLO"
//
// Return type: std::string
// Parameter: const std::string& str
//
// Hint: Loop through each char and use std::toupper(c)
// Write the ENTIRE function below (signature + body):
std::string toUpperCase(const std::string& str){
    std::string returnStr;
    for(char c : str){
        returnStr += std::toupper(c);
    }
    return returnStr;
}


// ============================================================
// TODO 10: arrayToVector
// ============================================================
// Write a function that converts a C-style array to a std::vector.
//
// Return type: std::vector<int>
// Parameters: int arr[], int size
//
// Hint: Create a vector and push_back each element
// Write the ENTIRE function below (signature + body):
std::vector<int> arrayToVector(int arr[], int size){
    std::vector<int> ret;
    for(int i = 0; i < size; i++) {
        ret.push_back(arr[i]);
    }
    return ret;

}



// ============================================================
// Main function - demonstrates your implementations
// ============================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 5: Arrays & Strings ===\n" << std::endl;

    // TODO 1: Test sumArray
    std::cout << "TODO 1 - sumArray:" << std::endl;
    int numbers[] = {1, 2, 3, 4, 5};
    std::cout << "  Sum of {1,2,3,4,5} = " << sumArray(numbers, 5) << std::endl;

    // TODO 2: Test getFirst
    std::cout << "\nTODO 2 - getFirst:" << std::endl;
    std::array<int, 5> stdArr = {10, 20, 30, 40, 50};
    std::cout << "  First element of {10,20,30,40,50} = " << getFirst(stdArr) << std::endl;

    // TODO 3: Test countChar
    std::cout << "\nTODO 3 - countChar:" << std::endl;
    const char* cstr = "hello world";
    std::cout << "  Count of 'l' in \"hello world\" = " << countChar(cstr, 'l') << std::endl;

    // TODO 4: Test getStringLength
    std::cout << "\nTODO 4 - getStringLength:" << std::endl;
    std::cout << "  Length of \"Hello\" = " << getStringLength("Hello") << std::endl;

    // TODO 5: Test concatenate
    std::cout << "\nTODO 5 - concatenate:" << std::endl;
    std::cout << "  concatenate(\"Hello\", \"World\") = " << concatenate("Hello", "World") << std::endl;

    // TODO 6: Test getSubstring
    std::cout << "\nTODO 6 - getSubstring:" << std::endl;
    std::cout << "  getSubstring(\"Hello World\", 0, 5) = " << getSubstring("Hello World", 0, 5) << std::endl;

    // TODO 7: Test findPosition
    std::cout << "\nTODO 7 - findPosition:" << std::endl;
    std::cout << "  findPosition(\"Hello World\", \"World\") = " << findPosition("Hello World", "World") << std::endl;
    std::cout << "  findPosition(\"Hello World\", \"xyz\") = " << findPosition("Hello World", "xyz") << std::endl;

    // TODO 8: Test replaceFirst
    std::cout << "\nTODO 8 - replaceFirst:" << std::endl;
    std::cout << "  replaceFirst(\"Hello World\", \"World\", \"C++\") = " << replaceFirst("Hello World", "World", "C++") << std::endl;

    // TODO 9: Test toUpperCase
    std::cout << "\nTODO 9 - toUpperCase:" << std::endl;
    std::cout << "  toUpperCase(\"Hello\") = " << toUpperCase("Hello") << std::endl;

    // TODO 10: Test arrayToVector
    std::cout << "\nTODO 10 - arrayToVector:" << std::endl;
    int arr[] = {1, 2, 3};
    std::vector<int> vec = arrayToVector(arr, 3);
    std::cout << "  Converted vector: ";
    for (int n : vec) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "\n=== Phase 1 Complete! Next: Project 1 ===" << std::endl;

    return 0;
}
#endif
