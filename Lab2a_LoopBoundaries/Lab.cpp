#include <iostream>
#include <string>
#include <vector>
#include <cctype>

// ================================================================
// Lab 2a: Loop Boundaries & Edge Cases (Reinforcement)
// ================================================================
// This lab focuses on getting loop boundaries right.
// You'll practice avoiding off-by-one errors and handling edge cases.
//
// KEY CONCEPTS:
//   1. i < size  vs  i <= size  (know when to use each!)
//   2. Check bounds BEFORE accessing: (i < size && arr[i] == x)
//   3. Always consider: what if the input is empty?
//
// COMMON TRAP from Project 1:
//   for(int i = size - 1; i > 0; i--)   // MISSES index 0!
//   for(int i = size - 1; i >= 0; i--)  // CORRECT - includes 0
// ================================================================

// ============================================================
// TODO 1: sumRange
// ============================================================
// Sum all integers from start to end, INCLUSIVE.
//
// Examples:
//   sumRange(1, 5)  -> 15  (1+2+3+4+5)
//   sumRange(3, 3)  -> 3   (just 3)
//   sumRange(0, 0)  -> 0   (just 0)
//   sumRange(-2, 2) -> 0   (-2+-1+0+1+2)
//   sumRange(5, 1)  -> 0   (invalid range, start > end)
//
// Think carefully: should you use < or <= in your loop condition?
//
// Hint: "INCLUSIVE" means the end value IS included in the sum.
//
// Return type: int
// Parameters: int start, int end
// Write the ENTIRE function below:
int sumRange(int start, int end){
    int ret = 0;

    if(start > end) {
        return 0;
    }
    
    for(int i = start; i <= end; i++) {
        ret += i;
    }
    return ret;
}



// ============================================================
// TODO 2: findFirst
// ============================================================
// Find the FIRST occurrence of target in the vector.
// Return the index if found, or -1 if not found.
//
// Examples:
//   findFirst({1, 2, 3, 2, 1}, 2) -> 1  (first 2 is at index 1)
//   findFirst({1, 2, 3}, 5)       -> -1 (not found)
//   findFirst({}, 1)              -> -1 (empty vector)
//   findFirst({5}, 5)             -> 0  (single element, found)
//
// CRITICAL: What if the vector is empty? Your loop should handle this
// naturally without crashing.
//
// Return type: int
// Parameters: const std::vector<int>& vec, int target
// Write the ENTIRE function below:
int findFirst(const std::vector<int>& vec, int target) {
    if(vec.empty()){
            return -1;
    } 

    for(size_t i = 0; i < vec.size(); i++){
        if(vec.at(i) == target){
            return i;
        }
    }
    return -1;


}



// ============================================================
// TODO 3: findLast
// ============================================================
// Find the LAST occurrence of target in the vector.
// Return the index if found, or -1 if not found.
//
// Examples:
//   findLast({1, 2, 3, 2, 1}, 2) -> 3  (last 2 is at index 3)
//   findLast({1, 2, 3}, 5)       -> -1 (not found)
//   findLast({}, 1)              -> -1 (empty vector)
//   findLast({2, 2, 2}, 2)       -> 2  (last index)
//
// Think: Which direction should you loop? What's tricky about
// looping backwards with unsigned types (size_t)?
//
// Hint: One approach is to loop forward and keep updating the result.
//       Another is to loop backward carefully with signed int.
//
// Return type: int
// Parameters: const std::vector<int>& vec, int target
// Write the ENTIRE function below:
int findLast(const std::vector<int>& vec, int target){
    int ret = -1;
    std::cout << std::endl;
    for(int i = vec.size() - 1; i >= 0; i--) {
        if(vec.at(i) == target){
            ret = i;
            break;
        }
    }
    return ret;
}


// ============================================================
// TODO 4: reverseInPlace
// ============================================================
// Reverse the vector IN PLACE (modify the original, don't return a new one).
// Use the two-pointer technique: swap from both ends moving inward.
//
// Examples:
//   {1, 2, 3, 4, 5} -> {5, 4, 3, 2, 1}
//   {1, 2, 3, 4}    -> {4, 3, 2, 1}
//   {1}             -> {1} (single element)
//   {}              -> {}  (empty vector)
//
// OFF-BY-ONE TRAP: When should the pointers stop? Think about:
//   - Odd length: {1, 2, 3} - middle element doesn't need swapping
//   - Even length: {1, 2, 3, 4} - all elements get swapped
//
// Hint: Use two indices, left starting at 0, right starting at size-1.
//       Stop when left >= right (they've met or crossed).
//       Use std::swap(vec[left], vec[right]) to swap.
//
// Return type: void
// Parameter: std::vector<int>& vec (reference - you're modifying it)
// Write the ENTIRE function below:
void reverseInPlace(std::vector<int>& vec){
    int left = 0;
    int right = vec.size() - 1;
    while(left <= right){
        std::swap(vec[left], vec[right]);
        right--;
        left ++;
    }
}



// ============================================================
// TODO 5: isPalindrome
// ============================================================
// Check if a string is a palindrome (reads the same forwards and backwards).
// Ignore case (treat 'A' and 'a' as the same).
// Only consider letters (ignore spaces, punctuation, numbers).
//
// Examples:
//   "racecar"       -> true
//   "Race Car"      -> true  (ignore space and case)
//   "A man a plan"  -> false (not a palindrome)
//   "Was it a car or a cat I saw" -> true
//   ""              -> true  (empty is palindrome)
//   "a"             -> true  (single char)
//
// BOUNDS CHECKING: You'll be comparing characters from both ends.
// Make sure you check bounds BEFORE accessing characters!
//
// Hint: Use two pointers (left and right). Skip non-letters.
//       Compare lowercase versions of letters.
//       std::isalpha(c) checks if c is a letter
//       std::tolower(c) converts to lowercase
//
// Return type: bool
// Parameter: const std::string& str
// Write the ENTIRE function below:
bool isPalindrome(const std::string& str){
    size_t left = 0;
    size_t right = 0;
    for(size_t i = 0; i < str.length(); i ++){
        right = i;
        left = str.length() - i-1;
        if(str[left] == str[right]){
            continue;
        } else {
            return false;
        }

    }
    return true;

}



// ============================================================
// TODO 6: countInRange
// ============================================================
// Count how many elements in the vector are within [min, max] (inclusive).
//
// Examples:
//   countInRange({1, 5, 3, 8, 2}, 2, 5) -> 3  (5, 3, 2 are in [2,5])
//   countInRange({1, 2, 3}, 10, 20)     -> 0  (none in range)
//   countInRange({}, 1, 10)             -> 0  (empty vector)
//   countInRange({5}, 5, 5)             -> 1  (5 is in [5,5])
//   countInRange({1, 2, 3}, 1, 3)       -> 3  (all in range)
//
// This one is simpler, but remember: inclusive means min and max
// themselves count as "in range".
//
// Return type: int
// Parameters: const std::vector<int>& vec, int min, int max
// Write the ENTIRE function below:
int countInRange(const std::vector<int>& vec, int min, int max) {
    int inRangeCount = 0;
    for(int i : vec){
        if(i >= min && i <= max){
           inRangeCount++; 
        }
    }
    return inRangeCount;
}


// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 2a: Loop Boundaries ===" << std::endl;
    std::cout << std::endl;

    // Test sumRange
    std::cout << "--- sumRange ---" << std::endl;
    std::cout << "sumRange(1, 5): " << sumRange(1, 5) << " (expected: 15)" << std::endl;
    std::cout << "sumRange(3, 3): " << sumRange(3, 3) << " (expected: 3)" << std::endl;
    std::cout << std::endl;
    // Test findFirst
    std::cout << "--- findFirst ---" << std::endl;
    std::vector<int> v1 = {1, 2, 3, 2, 1};
    std::cout << "findFirst({1,2,3,2,1}, 2): " << findFirst(v1, 2) << " (expected: 1)" << std::endl;
    std::cout << "findFirst({1,2,3,2,1}, 5): " << findFirst(v1, 5) << " (expected: -1)" << std::endl;
    std::cout << std::endl;

    // Test findLast
    std::cout << "--- findLast ---" << std::endl;
    std::cout << "findLast({1,2,3,2,1}, 2): " << findLast(v1, 2) << " (expected: 3)" << std::endl;
    std::cout << std::endl;

    // Test isPalindrome
    std::cout << "--- isPalindrome ---" << std::endl;
    std::cout << "isPalindrome(\"racecar\"): " << (isPalindrome("racecar") ? "true" : "false") << std::endl;
    std::cout << "isPalindrome(\"hello\"): " << (isPalindrome("hello") ? "true" : "false") << std::endl;
    std::cout << std::endl;
    // Test reverseInPlace
    std::cout << "--- reverseInPlace ---" << std::endl;
    std::vector<int> v2 = {1, 2, 3, 4, 5};
    reverseInPlace(v2);
    std::cout << "Reversed {1,2,3,4,5}: ";
    for (int x : v2) std::cout << x << " ";
    std::cout << "(expected: 5 4 3 2 1)" << std::endl;
    std::cout << std::endl;
    // Test countInRange
    std::cout << "--- countInRange ---" << std::endl;
    std::vector<int> v3 = {1, 5, 3, 8, 2};
    std::cout << "countInRange({1,5,3,8,2}, 2, 5): " << countInRange(v3, 2, 5) << " (expected: 3)" << std::endl;
    return 0;
}
#endif
