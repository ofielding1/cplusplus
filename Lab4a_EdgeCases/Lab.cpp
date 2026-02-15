#include <iostream>
#include <string>
#include <vector>
#include <cctype>

// ================================================================
// Lab 4a: Array & String Edge Cases (Reinforcement)
// ================================================================
// This lab focuses on handling edge cases correctly:
//   1. Empty inputs
//   2. Array initialization
//   3. First/last element special handling
//   4. Division by zero
//
// KEY CONCEPTS from Project 1:
//   - int arr[128];     // GARBAGE values!
//   - int arr[128] = {};// All zeros - CORRECT
//   - Trailing space after last word
//   - Empty string returns should be handled
// ================================================================

// ============================================================
// TODO 1: histogram
// ============================================================
// Count the frequency of each lowercase letter in the string.
// Return a vector of 26 integers (index 0 = 'a', index 25 = 'z').
// Ignore uppercase letters, digits, spaces, and punctuation.
//
// Examples:
//   "hello"     -> [0,0,0,0,1,0,0,1,0,0,0,2,0,0,1,0,...] (e=1, h=1, l=2, o=1)
//   "Hello"     -> [0,0,0,0,1,0,0,0,0,0,0,2,0,0,1,0,...] (H ignored, ello counted)
//   ""          -> [0,0,0,0,0,...] (all zeros)
//   "123!@#"    -> [0,0,0,0,0,...] (all zeros, no letters)
//
// CRITICAL: You MUST initialize your counting array properly!
//   int counts[26] = {};  // All zeros - CORRECT
//   int counts[26];       // Garbage values - WRONG!
//
// Hint: For a lowercase letter c, the index is (c - 'a').
//       'a' - 'a' = 0, 'b' - 'a' = 1, etc.
//
// Return type: std::vector<int>
// Parameter: const std::string& text
// Write the ENTIRE function below:
std::vector<int> histogram(const std::string& text) {
    int counts[26] = {};
    std::vector<int> returnLetters;
    for(char c : text) {
        if(std::islower(c)){
            counts[c-'a'] += 1;
        }
    }
    for(int letter : counts){
        returnLetters.push_back(letter);
    }
    return returnLetters; 
}


// ============================================================
// TODO 2: normalizeSpaces
// ============================================================
// Remove leading spaces, trailing spaces, and reduce multiple
// consecutive spaces to single spaces.
//
// This is similar to Project 1's removeExtraSpaces, but this time
// think carefully about the edge cases BEFORE coding.
//
// Examples:
//   "  Hello   World  " -> "Hello World"
//   "Hello"             -> "Hello"
//   "   "               -> ""
//   ""                  -> ""
//   "  a  b  c  "       -> "a b c"
//
// EDGE CASES to handle:
//   1. Empty string
//   2. String with only spaces
//   3. No leading/trailing spaces (already normalized)
//   4. String with single character
//
// Hint: Build a new string. Track whether you just added a space.
//       Only add a space if the result isn't empty and you haven't just added one.
//       Check for trailing space at the end.
//
// Return type: std::string
// Parameter: const std::string& text
// Write the ENTIRE function below:
std::string normalizeSpaces(const std::string& text) {

    std::string returnStr = "";
    bool prevCharSpace = true;

    if(text.empty()){ // check for empty string
        return returnStr;
    }
    for(char c : text){
        if(std::isalpha(c)){ //is a alpha    
            returnStr += c;
            prevCharSpace = false;
        } else { //current character is not a alpha
            if(!prevCharSpace){ //previous character is not a space
                returnStr += " ";
                prevCharSpace = true;;
            }
        }
    }
    if(!returnStr.empty() && !std::isalpha(returnStr.back())){
        returnStr.pop_back();
    }

return returnStr;

}


// ============================================================
// TODO 3: splitString
// ============================================================
// Split a string by a delimiter character into a vector of strings.
//
// Examples:
//   "a,b,c", ','     -> {"a", "b", "c"}
//   "hello", ','     -> {"hello"} (no delimiter found)
//   "", ','          -> {} (empty string -> empty vector)
//   "a,,b", ','      -> {"a", "", "b"} (empty string between delimiters)
//   ",a,", ','       -> {"", "a", ""} (leading/trailing delimiters)
//
// EDGE CASES to handle:
//   1. Empty input string
//   2. No delimiter in string
//   3. Consecutive delimiters (empty strings between)
//   4. Delimiter at start or end
//
// Hint: Build current word character by character.
//       When you hit delimiter, push current word (even if empty) and reset.
//       Don't forget the last word after the loop!
//
// Return type: std::vector<std::string>
// Parameters: const std::string& text, char delimiter
// Write the ENTIRE function below:
std::vector<std::string> splitString(const std::string& text, char delimiter) {
    std::vector<std::string> retVec;

    std::string currWord;
    if(text.empty()) {
        return retVec;
    }
    for(char c : text){
        if(c!=delimiter) {
            currWord+=c;
        }
        if(c == delimiter){
            retVec.push_back(currWord);
            currWord = "";
        }
    }
    retVec.push_back(currWord);
    return retVec;
}


// ============================================================
// TODO 4: joinStrings
// ============================================================
// Join a vector of strings with a delimiter string between them.
// NO delimiter after the last string!
//
// Examples:
//   {"a", "b", "c"}, "-"  -> "a-b-c"
//   {"hello"}, "-"        -> "hello" (single element, no delimiter)
//   {}, "-"               -> "" (empty vector)
//   {"a", "b"}, ", "      -> "a, b" (delimiter can be multiple chars)
//   {"", "", ""}, "-"     -> "--" (empty strings still get delimiters)
//
// CRITICAL: The delimiter goes BETWEEN elements, not after the last one!
//   WRONG: "a-b-c-"
//   RIGHT: "a-b-c"
//
// Hint: Handle first element specially (no delimiter before it),
//       then prepend delimiter before each subsequent element.
//
// Return type: std::string
// Parameters: const std::vector<std::string>& strings, const std::string& delimiter
// Write the ENTIRE function below:
std::string joinStrings(const std::vector<std::string>& strings, const std::string& delimiter) {
    std::string outputString = "";
    for(std::string c : strings){
        outputString+=c;
        outputString+=delimiter;
    }
    if(!outputString.empty() && !delimiter.empty()) {
        for(size_t i = 0; i < delimiter.length(); i++){
            outputString.pop_back();
        }
    }
    return outputString;
    //deal with last one
}


// ============================================================
// TODO 5: rotateLeft
// ============================================================
// Rotate a vector left by k positions.
// Elements that fall off the left side wrap around to the right.
//
// Examples:
//   {1,2,3,4,5}, k=2 -> {3,4,5,1,2}
//   {1,2,3}, k=1     -> {2,3,1}
//   {1,2,3}, k=0     -> {1,2,3} (no rotation)
//   {1,2,3}, k=3     -> {1,2,3} (full rotation = no change)
//   {1,2,3}, k=4     -> {2,3,1} (k > size, same as k=1)
//   {}, k=5          -> {} (empty stays empty)
//   {1}, k=100       -> {1} (single element, any rotation)
//
// EDGE CASES to handle:
//   1. k = 0 (no rotation)
//   2. k >= size (use modulo!)
//   3. Empty vector
//   4. Single element
//
// Hint: First, handle k >= size using k = k % size.
//       But be careful: what if size is 0? (division by zero!)
//
// Return type: void (modify in place)
// Parameters: std::vector<int>& vec, int k
// Write the ENTIRE function below:
void rotateLeft(std::vector<int>& vec, int k) {
    std::vector<int> vec2;
    if(vec.empty()){
        return;
    }
    if(size_t(k) > vec.size() && k > 0){
        k = k % vec.size();
    }
    if(vec.size() == 1){
        return;
    }
    for(size_t i = k; i < vec.size(); i++) {
            vec2.push_back(vec.at(i));
    }
    for(size_t j = 0; j < size_t(k); j++){
        vec2.push_back(vec.at(j));
    }
    vec = vec2;

}


// ============================================================
// TODO 6: removeDuplicates
// ============================================================
// Remove CONSECUTIVE duplicate elements from a vector in place.
// Only consecutive duplicates are removed, not all duplicates.
//
// Examples:
//   {1,1,2,2,2,3} -> {1,2,3}
//   {1,2,1,2}     -> {1,2,1,2} (not consecutive, keep all)
//   {1,1,1,1}     -> {1}
//   {1,2,3}       -> {1,2,3} (no duplicates)
//   {1}           -> {1}
//   {}            -> {}
//
// EDGE CASES to handle:
//   1. Empty vector
//   2. Single element
//   3. All same elements
//   4. No consecutive duplicates
//
// Hint: Build result by only adding element if it's different from the last added
//       You can either modify in place or build a new vector and assign back.
//
// Return type: void (modify in place)
// Parameter: std::vector<int>& vec
// Write the ENTIRE function below:
void removeDuplicates(std::vector<int>& vec) {
    std::vector<int> newVec;
    if(vec.empty()) {
        return;
    }
    if(vec.size() == 1) {
        return;
    }
    int prev = vec.at(0);
    newVec.push_back(prev);
    for(size_t i = 1; i < vec.size(); i++) {
        std::cout << "Prev: " << prev << " Vec.at("<< vec.at(i) << ")"<< std::endl;
        if(vec.at(i) == prev) {
            continue;
        } else {
            prev = vec.at(i);
            newVec.push_back(vec.at(i));
        }
    }
    vec = newVec;
}
// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 4a: Edge Cases ===" << std::endl;
    std::cout << std::endl;

    // Test histogram
    std::cout << "--- histogram ---" << std::endl;
    std::vector<int> hist = histogram("hello");
    std::cout << "histogram(\"hello\"): e=" << hist[4] << ", h=" << hist[7]
              << ", l=" << hist[11] << ", o=" << hist[14] << std::endl;
    std::cout << std::endl;

    // Test normalizeSpaces
    std::cout << "--- normalizeSpaces ---" << std::endl;
    std::cout << "\"  Hello   World  \" -> \"" << normalizeSpaces("  Hello   World  ") << "\"" << std::endl;
    std::cout << "\"   \" -> \"" << normalizeSpaces("   ") << "\"" << std::endl;
    std::cout << std::endl;

    // Test splitString
    std::cout << "--- splitString ---" << std::endl;
    std::vector<std::string> parts = splitString("a,b,c", ',');
    std::cout << "\"a,b,c\" split by ',': {";
    for (size_t i = 0; i < parts.size(); i++) {
        std::cout << "\"" << parts[i] << "\"" << (i < parts.size()-1 ? ", " : "");
    }
    std::cout << "}" << std::endl;
    std::cout << std::endl;

/*
    // Test joinStrings
    std::cout << "--- joinStrings ---" << std::endl;
    std::cout << "join {\"a\",\"b\",\"c\"} with \"-\": \"" << joinStrings({"a", "b", "c"}, "-") << "\"" << std::endl;
    std::cout << std::endl;

    // Test rotateLeft
    std::cout << "--- rotateLeft ---" << std::endl;
    std::vector<int> v1 = {1, 2, 3, 4, 5};
    rotateLeft(v1, 2);
    std::cout << "{1,2,3,4,5} rotated left by 2: {";
    for (size_t i = 0; i < v1.size(); i++) {
        std::cout << v1[i] << (i < v1.size()-1 ? ", " : "");
    }
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    // Test removeDuplicates
    std::cout << "--- removeDuplicates ---" << std::endl;
    std::vector<int> v2 = {1, 1, 2, 2, 2, 3};
    removeDuplicates(v2);
    std::cout << "{1,1,2,2,2,3} after removing consecutive dupes: {";
    for (size_t i = 0; i < v2.size(); i++) {
        std::cout << v2[i] << (i < v2.size()-1 ? ", " : "");
    }
    std::cout << "}" << std::endl;
*/
    return 0;
}
#endif
