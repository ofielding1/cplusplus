#include <iostream>
#include <string>
#include <vector>
#include <cctype>

// ================================================================
// Lab 5a: Integration Challenge (Reinforcement)
// ================================================================
// This lab combines ALL the concepts from Labs 1a-4a:
//   - Boolean logic (Lab 1a)
//   - Loop boundaries (Lab 2a)
//   - State tracking (Lab 3a)
//   - Edge cases (Lab 4a)
//
// Each problem requires multiple concepts working together.
// Think carefully before coding!
// ================================================================

// ============================================================
// TODO 1: parseNumbers
// ============================================================
// Extract all integers from a string and return them as a vector.
// Numbers can be negative (preceded by -).
// Numbers are separated by non-digit characters.
//
// Examples:
//   "abc123def456"     -> {123, 456}
//   "The answer is 42" -> {42}
//   "-5 and -10"       -> {-5, -10}
//   "no numbers here"  -> {}
//   ""                 -> {}
//   "12-34"            -> {12, -34} (hyphen acts as negative sign)
//   "5"                -> {5}
//   "  123  "          -> {123}
//
// CONCEPTS NEEDED:
//   - State tracking: Am I currently building a number?
//   - Edge cases: Empty string, no numbers
//   - Loop boundaries: Processing the last number
//
// Hints:
//   - Track whether you're in a number and whether it's negative
//   - Build the number digit by digit: num = num * 10 + digit
//   - Don't forget to push the last number after the loop!
//   - A '-' only makes a number negative if followed by a digit
//
// Return type: std::vector<int>
// Parameter: const std::string& text
// Write the ENTIRE function below:
std::vector<int> parseNumbers(const std::string& text) {
    std::vector<int> retVec;
    bool isNegative = false;
    int curNum = 0;
    for(char c : text){
        if(isdigit(c)) { //is the current character an int?
                curNum = curNum * 10 + ( c- '0');
            }
        if(!isdigit(c)){// we have a character
            if(curNum != 0) {
                if(isNegative) curNum = -curNum;
                retVec.push_back(curNum);
                isNegative = false;
                curNum = 0;
        }
        if(c == '-'){
            isNegative = true;
        }
        }
    }
    if(curNum != 0){
        if(isNegative) curNum = -curNum;
        retVec.push_back(curNum);
        isNegative = false;
    }
    return retVec;
}



// ============================================================
// TODO 2: compressString
// ============================================================
// Compress a string using run-length encoding.
// Each character is followed by its count.
// Single characters still get a count of 1.
//
// Examples:
//   "aaabbc"    -> "a3b2c1"
//   "abc"       -> "a1b1c1"
//   "aaa"       -> "a3"
//   ""          -> ""
//   "a"         -> "a1"
//   "aabbaa"    -> "a2b2a2" (runs are consecutive only)
//
// CONCEPTS NEEDED:
//   - State tracking: Current character and its count
//   - Edge cases: Empty string, single character
//   - Loop boundaries: Handle the last run after the loop
//
// Hints:
//   - Track the current character and how many times you've seen it
//   - When character changes, output the previous run
//   - Don't forget the last run after the loop!
//   - Use std::to_string(count) to convert count to string
//
// Return type: std::string
// Parameter: const std::string& text
// Write the ENTIRE function below:
std::string compressString(const std::string& text){
    char curChar = ' ';
    char prevChar = ' ';
    int curCharCount = 1;
    std::string returnStr;
    //edge cases
    if(text.empty()){
        return text + "1";
    }

    if(text.length() == 1){
        return text;
    }

    for(size_t i = 0; i < text.length(); i++) {
        curChar = text[i];
        if(curChar == prevChar){
            curCharCount++;
        } else {
            if(prevChar != ' '){
                returnStr += prevChar;
                returnStr += std::to_string(curCharCount);
                curCharCount = 1;
            }
        }
        prevChar = curChar;
    }
    returnStr += prevChar;
    returnStr += std::to_string(curCharCount);
    return returnStr;

}



// ============================================================
// TODO 3: isAnagram
// ============================================================
// Check if two strings are anagrams (same letters, different order).
// Ignore case (treat 'A' and 'a' as the same).
// Ignore non-letter characters (spaces, punctuation, digits).
//
// Examples:
//   "listen", "silent"     -> true
//   "Hello", "hello"       -> true (same letters)
//   "Debit Card", "Bad Credit" -> true
//   "hello", "world"       -> false
//   "", ""                 -> true (both empty)
//   "a", "a"               -> true
//   "ab", "ba"             -> true
//   "aab", "abb"           -> false
//
// CONCEPTS NEEDED:
//   - Array initialization: Character frequency counts
//   - Boolean logic: All counts must match
//   - Edge cases: Empty strings, same string
//
// Hints:
//   - Count letter frequencies for both strings
//   - Use two arrays of 26 ints (one per string)
//   - Compare the arrays (element by element)
//   - Remember: comparing arrays with == compares pointers, not contents!
//
// Return type: bool
// Parameters: const std::string& str1, const std::string& str2
// Write the ENTIRE function below:
bool isAnagram(const std::string& str1, const std::string& str2) {
    int cnt1[26] = {0};
    int cnt2[26] = {0};
    if(str1.empty() && str2.empty()){
        return true;
    }
    if(str1 == str2){
        return true;
    }
    for(size_t i = 0; i < str1.length(); i++) {
        if(std::isalpha(str1[i])){
            cnt1[std::tolower(str1[i]) - 'a'] += 1;
        }
    }
    for(size_t i = 0; i < str2.length(); i++) {
        if(std::isalpha(str2[i])){
            cnt2[std::tolower(str2[i]) - 'a'] += 1;
        }
    }
    for(int i = 0; i < 26; i++){
        if(cnt1[i] != cnt2[i]){
            return false;
        }
    }
    return true;

}



// ============================================================
// TODO 4: findMissingNumber
// ============================================================
// Given a vector containing n distinct numbers from 0 to n,
// find the one number that is missing.
//
// Examples:
//   {3, 0, 1}       -> 2  (0,1,2,3 but 2 is missing)
//   {0, 1}          -> 2  (0,1,2 but 2 is missing)
//   {9,6,4,2,3,5,7,0,1} -> 8
//   {0}             -> 1  (0,1 but 1 is missing)
//   {}              -> 0  (only 0 should exist, it's missing)
//
// CONCEPTS NEEDED:
//   - Edge cases: Empty vector
//   - Math insight: Sum of 0 to n is n*(n+1)/2
//
// Hints:
//   - The vector has n elements, containing numbers from 0 to n
//   - So one number from 0 to n is missing
//   - Expected sum = n * (n + 1) / 2 where n = vec.size()
//   - Actual sum = sum of all elements in vec
//   - Missing = Expected - Actual
//
// Return type: int
// Parameter: const std::vector<int>& vec
// Write the ENTIRE function below:
int findMissingNumber(const std::vector<int>& vec){
    if(vec.empty()){
        return 0;
    }
    int actualTotal = 0;

    int expectedSum = vec.size() * (vec.size() + 1) / 2;
    for(int i : vec){
        actualTotal += i;
    }
    return expectedSum - actualTotal;
}


// ============================================================
// TODO 5: validateBrackets
// ============================================================
// Check if brackets in a string are balanced.
// Handle three types: (), [], {}
// Other characters are ignored.
//
// Examples:
//   "()"           -> true
//   "()[]{}"       -> true
//   "([])"         -> true
//   "([)]"         -> false (interleaved incorrectly)
//   "((("          -> false (unclosed)
//   ""             -> true (empty is balanced)
//   "hello"        -> true (no brackets)
//   "{[()]}"       -> true
//   "([{}])"       -> true
//   "[(])"         -> false
//
// CONCEPTS NEEDED:
//   - State tracking: Stack of open brackets
//   - Boolean logic: Matching pairs
//   - Edge cases: Empty string, unmatched brackets
//
// Hints:
//   - Use a vector<char> as a stack (push_back to push, pop_back to pop)
//   - When you see an opening bracket, push it
//   - When you see a closing bracket, check if it matches the top
//   - At the end, the stack should be empty
//   - Watch out for closing bracket when stack is empty!
//
// Return type: bool
// Parameter: const std::string& text
// Write the ENTIRE function below:
bool validateBrackets(const std::string& text) {
    if(text.empty()){
        return true;
    }
    std::vector<char> bracketStack;
    for(char c : text){
        if(c == '{' || c == '[' || c == '(') {
            bracketStack.push_back(c);
        }
        else if (c == '}' || c == ']' || c == ')') {
            if(bracketStack.empty()){
                return false;
            }
            else if(c == '}' && bracketStack.back() == '{') {
                bracketStack.pop_back();
            } 
            else if(c == ']' && bracketStack.back() == '[') {
                bracketStack.pop_back();
            }
            else if (c == ')' && bracketStack.back() =='(') {
                bracketStack.pop_back();
            }
            else {
                return false;
            }
        }
    }
    if(bracketStack.empty()){
        return true;
    }
    return false;
}


// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 5a: Integration Challenge ===" << std::endl;
    std::cout << std::endl;

    // Test parseNumbers
    std::cout << "--- parseNumbers ---" << std::endl;
    std::vector<int> nums = parseNumbers("abc123def456");
    std::cout << "\"abc123def456\" -> {";
    for (size_t i = 0; i < nums.size(); i++) {
        std::cout << nums[i] << (i < nums.size()-1 ? ", " : "");
    }
    std::cout << "}" << std::endl;

    nums = parseNumbers("-5 and -10");
    std::cout << "\"-5 and -10\" -> {";
    for (size_t i = 0; i < nums.size(); i++) {
        std::cout << nums[i] << (i < nums.size()-1 ? ", " : "");
    }
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    // Test compressString
    std::cout << "--- compressString ---" << std::endl;
    std::cout << "\"aaabbc\" -> \"" << compressString("aaabbc") << "\"" << std::endl;
    std::cout << "\"abc\" -> \"" << compressString("abc") << "\"" << std::endl;
    std::cout << std::endl;
    // Test isAnagram
    std::cout << "--- isAnagram ---" << std::endl;
    std::cout << "\"listen\", \"silent\": " << (isAnagram("listen", "silent") ? "true" : "false") << std::endl;
    std::cout << "\"hello\", \"world\": " << (isAnagram("hello", "world") ? "true" : "false") << std::endl;
    std::cout << std::endl;

    // Test findMissingNumber
    std::cout << "--- findMissingNumber ---" << std::endl;
    std::cout << "{3,0,1} missing: " << findMissingNumber({3, 0, 1}) << " (expected: 2)" << std::endl;
    std::cout << "{0,1} missing: " << findMissingNumber({0, 1}) << " (expected: 2)" << std::endl;
    std::cout << std::endl;

    // Test validateBrackets
    std::cout << "--- validateBrackets ---" << std::endl;
    std::cout << "\"([])\": " << (validateBrackets("([])") ? "valid" : "invalid") << std::endl;
    std::cout << "\"([)]\": " << (validateBrackets("([)]") ? "valid" : "invalid") << std::endl;
    return 0;
}
#endif
