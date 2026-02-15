#include <iostream>
#include <string>
#include <vector>
#include <climits>

// ================================================================
// Lab 3a: Variables & State Tracking (Reinforcement)
// ================================================================
// This lab focuses on using the RIGHT number of variables.
// A common bug is trying to use one variable for two different purposes.
//
// KEY CONCEPT from Project 1:
// You wrote:
//   if(counts[i] > currLongest) {
//       currLongest = i;  // Storing INDEX, but comparing COUNT!
//   }
//
// The fix was to use TWO variables:
//   - One for the highest COUNT seen
//   - One for the INDEX of that count
//
// RULE: If you're comparing X but storing Y, you need two variables.
// ================================================================

// ============================================================
// TODO 1: findMinMax
// ============================================================
// Find both the minimum and maximum values in a vector.
// Return them via output parameters (pass by reference).
//
// Examples:
//   {3, 1, 4, 1, 5} -> min=1, max=5
//   {5}             -> min=5, max=5
//   {-3, -1, -4}    -> min=-4, max=-1
//
// Edge case: If vector is empty, set both min and max to 0.
//
// Think: You need to track TWO things independently (min AND max).
//        Don't try to be clever with one variable!
//
// Hint: Initialize min to INT_MAX and max to INT_MIN, then update as you go.
//       Or initialize both to the first element (after checking non-empty).
//
// Return type: void
// Parameters: const std::vector<int>& vec, int& min, int& max
// Write the ENTIRE function below:
void findMinMax(const std::vector<int>& vec, int& min, int& max) {
min = INT_MAX;
max = INT_MIN;
    for(int i : vec){
        if(i > max){
            max = i;
        } 
        if(i < min){
            min = i;
        }
    }
}



// ============================================================
// TODO 2: secondLargest
// ============================================================
// Find the second largest value in the vector.
// Return INT_MIN if there's no second largest (fewer than 2 unique values).
//
// Examples:
//   {3, 1, 4, 1, 5} -> 4  (largest is 5, second is 4)
//   {5, 5, 5}       -> INT_MIN (only one unique value)
//   {1, 2}          -> 1
//   {1}             -> INT_MIN (only one element)
//   {}              -> INT_MIN (empty)
//
// Think: You need to track the largest AND the second largest.
//        That's TWO separate variables.
//
// Hint: Be careful when updating. If you find a new largest,
//       the old largest becomes the second largest.
//
// Return type: int
// Parameter: const std::vector<int>& vec
// Write the ENTIRE function below:
int secondLargest(const std::vector<int>& vec) {
    int biggest = INT_MIN;
    int secondBiggest = INT_MIN;

    for(int num : vec){
        if(num > biggest){
            if(biggest != INT_MIN){
               secondBiggest = biggest; 
            }
            biggest = num;
        } else if (num > secondBiggest && num != biggest){
            secondBiggest = num;
        }
    }
    return secondBiggest;
}



// ============================================================
// TODO 3: countTransitions
// ============================================================
// Count how many times the text transitions between states:
//   - Return two counts via output parameters:
//     1. wordStarts: transitions from non-letter to letter
//     2. wordEnds: transitions from letter to non-letter
//
// Examples:
//   "Hello World" -> wordStarts=2, wordEnds=2
//   "  Hello  "   -> wordStarts=1, wordEnds=1
//   "Hi"          -> wordStarts=1, wordEnds=1
//   ""            -> wordStarts=0, wordEnds=0
//   "   "         -> wordStarts=0, wordEnds=0
//
// Think: You're tracking TWO different counts AND the previous state.
//        That's at least THREE variables!
//
// Hint: Track whether the previous character was a letter.
//       Use std::isalpha(c) to check if c is a letter.
//
// Return type: void
// Parameters: const std::string& text, int& wordStarts, int& wordEnds
// Write the ENTIRE function below:
void countTransitions(const std::string& text, int& wordStarts, int& wordEnds){
    wordStarts = 0;
    wordEnds = 0;
    char prevChar = ' '; 
    for(char c : text){
        if(std::isalpha(c) && !std::isalpha(prevChar)){ //current character is a letter & prev is space
            wordStarts++;
        }
        if(!std::isalpha(c) && std::isalpha(prevChar)){ 
            wordEnds++;
        }
        prevChar = c;
    }
    if(!text.empty() && std::isalpha(text.back())){
        wordEnds++;
    }
    
}


// ============================================================
// TODO 4: runningAverage
// ============================================================
// Return a vector where each element is the average of all elements
// up to and including that position.
//
// Examples:
//   {1, 2, 3, 4}  -> {1.0, 1.5, 2.0, 2.5}
//                    (1/1, 3/2, 6/3, 10/4)
//   {10}         -> {10.0}
//   {}           -> {}
//   {2, 4, 6}    -> {2.0, 3.0, 4.0}
//
// Think: To compute an average, you need the SUM and the COUNT.
//        Track both as you iterate!
//
// Hint: Running sum divided by (index + 1) gives running average.
//
// Return type: std::vector<double>
// Parameter: const std::vector<int>& vec
// Write the ENTIRE function below:
std::vector<double> runningAverage(const std::vector<int>& vec) {
    double runningAvg = 0.0;
    int runningSum = 0;
    std::vector<double> returnVec;
    for(size_t i = 0; i < vec.size(); i++) {
        runningSum+=vec.at(i);
        runningAvg = double(runningSum) / double(i+1);
        returnVec.push_back(runningAvg);
    }
    return returnVec;    
}



// ============================================================
// TODO 5: findPeaks
// ============================================================
// A "peak" is an element that is strictly greater than both its neighbors.
// Return a vector of all peak VALUES (not indices).
// First and last elements cannot be peaks (they don't have two neighbors).
//
// Examples:
//   {1, 3, 2, 4, 1} -> {3, 4}  (3 > 1 and 3 > 2; 4 > 2 and 4 > 1)
//   {1, 2, 3, 4, 5} -> {}      (no peaks, always increasing)
//   {5, 4, 3, 2, 1} -> {}      (no peaks, always decreasing)
//   {1, 3, 1}       -> {3}     (3 > 1 on both sides)
//   {1, 2}          -> {}      (need at least 3 elements for a peak)
//   {}              -> {}
//
// Think: For each element, you need to compare it to BOTH neighbors.
//        You need access to prev, current, and next.
//
// Hint: Loop from index 1 to size-2 (skip first and last).
//       Check if vec[i] > vec[i-1] AND vec[i] > vec[i+1].
//
// Return type: std::vector<int>
// Parameter: const std::vector<int>& vec
// Write the ENTIRE function below:
std::vector<int> findPeaks(const std::vector<int>& vec){
    int prev = 0;
    int curr = 0;
    int next = 0;

    std::vector<int> peaks;
    for(size_t i = 0; i < vec.size(); i++){
        std::cout << "loop no: " << i+1 << std::endl;
        curr = vec.at(i);
        std::cout << "Start of loop Curr: " << curr << " Prev: " << prev << " Next: " << next << std::endl;
        if(i != 0){
            prev = vec.at(i-1); 
        }
        if(i != vec.size() - 1){
            next = vec.at(i+1);
        }

        if(prev != 0 && next != 0){
            if(prev < curr && curr > next){
                peaks.push_back(vec.at(i));
            }
        }
        //deal with beginning of vector
        std::cout << "End of loop Curr: " << curr << " Prev: " << prev << " Next: " << next << std::endl;
        std::cout << "___________" << std::endl;
    }
    return peaks;

}

// ============================================================
// TODO 6: longestStreak
// ============================================================
// Find the length of the longest consecutive sequence of equal values.
//
// Examples:
//   {1, 1, 2, 2, 2, 1} -> 3  (the three 2's)
//   {1, 2, 3, 4}       -> 1  (all different, max streak is 1)
//   {5, 5, 5, 5}       -> 4  (all same)
//   {1}                -> 1
//   {}                 -> 0
//
// Think: You need to track the CURRENT streak length AND the MAX streak seen.
//        That's TWO variables! Don't mix them up.
//
// When you find a new value:
//   - Check if current streak > max streak, update max if so
//   - Reset current streak to 1
// When you find same value:
//   - Increment current streak
//
// Don't forget to check at the END - the longest streak might be at the end!
//
// Return type: int
// Parameter: const std::vector<int>& vec
// Write the ENTIRE function below:
int longestStreak(const std::vector<int>& vec){
    int currentStreakCount = 1;
    int maxStreak = 1;
    int prev = 0;

    if(vec.size() == 0){
        return 0;
    }

    for(size_t i = 0; i < vec.size(); i++){
        if(i != 0){
            prev = vec.at(i-1);
        }

        if(vec.at(i) == prev) {
            currentStreakCount++;
        } else {
            if(maxStreak < currentStreakCount){
                maxStreak = currentStreakCount;
            }
            currentStreakCount = 1;
        }
    }
    return maxStreak;
}



// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Lab 3a: State Tracking ===" << std::endl;
    std::cout << std::endl;

    // Test findMinMax
    std::cout << "--- findMinMax ---" << std::endl;
    std::vector<int> v1 = {3, 1, 4, 1, 5};
    int min, max;
    findMinMax(v1, min, max);
    std::cout << "{3,1,4,1,5} -> min=" << min << ", max=" << max << std::endl;
    std::cout << std::endl;
    // Test secondLargest
    std::cout << "--- secondLargest ---" << std::endl;
    std::cout << "{3,1,4,1,5} -> " << secondLargest(v1) << " (expected: 4)" << std::endl;
    std::cout << "{5,5,5} -> " << secondLargest({5, 5, 5}) << " (expected: INT_MIN)" << std::endl;
    std::cout << std::endl;

    // Test countTransitions
    std::cout << "--- countTransitions ---" << std::endl;
    int starts, ends;
    countTransitions("Hello World ", starts, ends);
    std::cout << "\"Hello World\" -> starts=" << starts << ", ends=" << ends << std::endl;
    std::cout << std::endl;

    // Test runningAverage
    std::cout << "--- runningAverage ---" << std::endl;
    std::vector<double> avg = runningAverage({1, 2, 3, 4});
    std::cout << "{1,2,3,4} -> {";
    for (size_t i = 0; i < avg.size(); i++) {
        std::cout << avg[i] << (i < avg.size()-1 ? ", " : "");
    }
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    // Test findPeaks
    std::cout << "--- findPeaks ---" << std::endl;
    std::vector<int> peaks = findPeaks({1, 3, 2, 4, 1});
    std::cout << "{1,3,2,4,1} peaks: {";
    for (size_t i = 0; i < peaks.size(); i++) {
        std::cout << peaks[i] << (i < peaks.size()-1 ? ", " : "");
    }
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    // Test longestStreak
    std::cout << "--- longestStreak ---" << std::endl;
    std::cout << "{1,1,2,2,2,1} -> " << longestStreak({1, 1, 2, 2, 2, 1}) << " (expected: 3)" << std::endl;
    return 0;
}
#endif
