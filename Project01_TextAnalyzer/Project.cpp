#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cctype>

// ================================================================
// Project 1: Text Analyzer
// ================================================================
// This project combines everything from Labs 1-5.
// Implement all 12 functions to build a complete text analysis tool.
//
// Tips:
// - Read each TODO carefully before coding
// - Test incrementally (don't write all 12 at once!)
// - Use functions you've already written when building later ones
// - Watch out for edge cases (empty strings, only spaces, etc.)
// ================================================================

// ================================================================
// PART A: BASIC COUNTING
// ================================================================

// ============================================================
// TODO 1: countWords
// ============================================================
// Count the number of words in a string.
// Words are separated by spaces.
// Multiple consecutive spaces should NOT create extra "words".
//
// Examples:
//   "Hello World" -> 2
//   "Hello  World" -> 2 (double space)
//   "  Hello  " -> 1 (leading/trailing spaces)
//   "" -> 0
//   "   " -> 0
//
// Return type: int
// Parameter: const std::string& text
//
// Hint: Track whether you're currently "inside" a word.
//       When you transition from space to non-space, you found a new word.
// Write the ENTIRE function below:
int countWords(const std::string& text){
    int count = 0;
    bool inWord = false;
    
    for(size_t i = 0; i < text.length(); i++){
        if(text[i] == ' '){
            if(inWord){ // end of word
                inWord = false;
            }
        } else {
            if(!inWord){
                count++;
                inWord = true;
            }
        }
    }    

    return count;
}
// ============================================================
// TODO 2: countSentences
// ============================================================
// Count the number of sentences in a string.
// A sentence ends with '.', '!', or '?'
//
// Examples:
//   "Hello. World!" -> 2
//   "What? Really!" -> 2
//   "Hello World" -> 0
//   "..." -> 3
//
// Return type: int
// Parameter: const std::string& text
//
// Hint: Just count the terminators. Don't overthink it.
// Write the ENTIRE function below:

int countSentences(const std::string& text){
    int count = 0;
    for(char c : text){
        if(c == '.' || c == '!' || c == '?'){
            count++;
        }
    }
    return count;
}


// ============================================================
// TODO 3: countVowels
// ============================================================
// Count vowels (a, e, i, o, u) - case insensitive.
//
// Examples:
//   "Hello" -> 2 (e, o)
//   "AEIOU" -> 5
//   "xyz" -> 0
//
// Return type: int
// Parameter: const std::string& text
//
// Hint: Convert each char to lowercase before checking.
//       Use std::tolower(c)
// Write the ENTIRE function below:
int countVowels(const std::string& text) {
    int count = 0;
    for(char c : text){
        if(std::tolower(c) == 'a' || std::tolower(c) == 'e' || std::tolower(c) == 'i' || std::tolower(c) == 'o' || std::tolower(c) == 'u'){
            count++;
        }
    }
    return count;
}



// ============================================================
// TODO 4: countConsonants
// ============================================================
// Count consonants (letters that are NOT vowels) - case insensitive.
//
// Examples:
//   "Hello" -> 3 (H, l, l)
//   "AEIOU" -> 0
//   "xyz" -> 3
//   "Hello World!" -> 7 (H, l, l, W, r, l, d)
//
// Return type: int
// Parameter: const std::string& text
//
// Hint: A consonant is a letter (std::isalpha) that's not a vowel.
// Write the ENTIRE function below:
int countConsonants(const std::string& text){
    int count = 0;
    for(char c : text){
        c = std::tolower(c);
        if(std::isalpha(c) && c != 'a' && c != 'e' && c != 'i' && c != 'o' && c != 'u'){
            count++;
        }
    }
    return count;
}



// ================================================================
// PART B: ANALYSIS FUNCTIONS
// ================================================================

// ============================================================
// TODO 5: averageWordLength
// ============================================================
// Calculate the average length of words in the text.
// Return 0.0 if there are no words.
//
// Examples:
//   "Hello World" -> 5.0  ((5+5)/2)
//   "I am here" -> 2.67   ((1+2+4)/3)
//   "Hi" -> 2.0
//   "" -> 0.0
//
// Return type: double
// Parameter: const std::string& text
//
// Hint: Total characters in words (not spaces) / number of words.
//       You can use countWords() to get the word count!
// Write the ENTIRE function below:
double averageWordLength(const std::string& text){
    double charCount = 0;
    int numOfWords = countWords(text);
    if(numOfWords == 0.0){
        return 0.0;
    }

    for(char c : text){
        if(c != ' '){
            charCount++;
        }
    }
    return charCount / numOfWords;
}



// ============================================================
// TODO 6: percentageUppercase
// ============================================================
// Calculate what percentage of LETTERS are uppercase.
// Only count letters (ignore spaces, punctuation, numbers).
// Return 0.0 if there are no letters.
//
// Examples:
//   "Hello" -> 20.0  (1 of 5 letters is uppercase)
//   "HELLO" -> 100.0
//   "hello" -> 0.0
//   "Hello World" -> 18.18  (2 of 11 letters, ignoring space)
//   "123" -> 0.0 (no letters)
//
// Return type: double
// Parameter: const std::string& text
//
// Hint: Count total letters and uppercase letters separately.
// Write the ENTIRE function below:
double percentageUppercase(const std::string& text){
    double count = 0.0;
    double totalCharCount = 0.0;
    for(char c : text){
        if(std::isalpha(c)){
            totalCharCount++;
            if(std::toupper(c) == c){
                count++;
            }
        }
    }
    if(totalCharCount == 0){
        return 0.0;
    }
    
    return (count / totalCharCount) * 100;
}


// ============================================================
// TODO 7: longestWord
// ============================================================
// Find and return the longest word in the text.
// If there's a tie, return the first longest word found.
// Return empty string if there are no words.
//
// Examples:
//   "Hello World" -> "Hello" (both 5, first wins)
//   "I am extraordinary" -> "extraordinary"
//   "" -> ""
//   "   " -> ""
//
// Return type: std::string
// Parameter: const std::string& text
//
// Hint: Track the current word you're building and the longest so far.
// Write the ENTIRE function below:
std::string longestWord(const std::string& text){
    bool inWord = false;
    std::vector<std::string> fullWords;
    std::string tempWord;
    for(size_t i = 0; i < text.length(); i++){
        if(text[i] == ' '){
            inWord = false;
        } else {
            if(inWord == false){ // new word found
                size_t j = i;
                while(j < text.length() && text[j] != ' ') {

                if(std::isalpha(text[j])){
                tempWord += text[j];
                }
                j++;
            }
                
            fullWords.push_back(tempWord);
            tempWord = "";
            }
            inWord = true;
        }
}
std::string longest;
for(const std::string& s : fullWords){
    if(longest.length() < s.length()){
        longest = s;
    }

}
return longest;


}


    


// ============================================================
// TODO 8: mostFrequentChar
// ============================================================
// Find the most frequently occurring character (case-sensitive).
// Ignore spaces.
// If there's a tie, return the first one that reached that count.
// Return '\0' if the string is empty or contains only spaces.
//
// Examples:
//   "hello" -> 'l' (appears twice)
//   "aabb" -> 'a' (tie, 'a' appears first)
//   "Hello World" -> 'l' (appears 3 times, space ignored)
//   "" -> '\0'
//   "   " -> '\0'
//
// Return type: char
// Parameter: const std::string& text
//
// Hint: Use an array of size 128 to count ASCII characters.
//       int counts[128] = {};  // initializes all to 0
//       counts['a']++;  // increment count for 'a'
// Write the ENTIRE function below:
char mostFrequentChar(const std::string& text){
    int counts[128] = {};
    for(char c : text){//adds a 1 to the array of character locations
        if(c != ' '){
            int a = int(c);
            counts[a]++;
        } 
    }
    int currLongest = 0;
    for(int i = 0; i < 128; i++){
        if(counts[i] > counts[currLongest]){
            currLongest = i;
        }
    }
    if(counts[currLongest] == 0){
        return '\0';
    }
    return char(currLongest);

}


// ================================================================
// PART C: TEXT TRANSFORMATION
// ================================================================

// ============================================================
// TODO 9: reverseWords
// ============================================================
// Reverse the ORDER of words (not the letters within words).
// Use single spaces between words in the result.
//
// Examples:
//   "Hello World" -> "World Hello"
//   "one two three" -> "three two one"
//   "Hello" -> "Hello"
//   "" -> ""
//   "  Hello   World  " -> "World Hello"
//
// Return type: std::string
// Parameter: const std::string& text
//
// Hint: Extract words into a vector, then build result in reverse.
//       std::vector<std::string> words;
// Write the ENTIRE function below:
std::string reverseWords(const std::string& text){

    bool inWord = false;
    std::vector<std::string> fullWords;
    std::string tempWord;
    for(size_t i = 0; i < text.length(); i++){
        if(text[i] == ' '){
            inWord = false;
        } else {
            if(inWord == false){ // new word found
                size_t j = i;
                while(j < text.length() && text[j] != ' ') {

                if(std::isalpha(text[j])){
                tempWord += text[j];
                }
                j++;
            }
                
            fullWords.push_back(tempWord);
            tempWord = "";
            }
            inWord = true;
        }
    }
        std::string retString;
        for(int i = int(fullWords.size()) - 1; i >= 0; i--){
            retString += fullWords.at(i);
            if(i != 0){
                retString += ' ';
            }
        }
    return retString;
}



// ============================================================
// TODO 10: removeExtraSpaces
// ============================================================
// Remove leading spaces, trailing spaces, and reduce multiple
// spaces between words to single spaces.
//
// Examples:
//   "  Hello   World  " -> "Hello World"
//   "Hello World" -> "Hello World"
//   "   " -> ""
//   "" -> ""
//
// Return type: std::string
// Parameter: const std::string& text
//
// Hint: Build a new string. Track if you just added a space.
//       At the end, remove any trailing space.
// Write the ENTIRE function below:
std::string removeExtraSpaces(const std::string& text){
    bool spaceAdded = false;
    std::string returnWord;
   
    for(size_t i = 0; i < text.length(); i++) {
        if(text[i] != ' ') { 
            spaceAdded = false;
            returnWord += text[i];
        }
        else {
            if(spaceAdded == false && returnWord.length() != 0){
                returnWord += ' ';
                spaceAdded = true;
            }
        }
    }
    if(!returnWord.empty() &&returnWord.back() == ' '){
        returnWord.pop_back();
    }
    return returnWord;
}


// ============================================================
// TODO 11: titleCase
// ============================================================
// Convert text to title case:
// - First letter of each word is uppercase
// - All other letters are lowercase
//
// Examples:
//   "hello world" -> "Hello World"
//   "HELLO WORLD" -> "Hello World"
//   "hELLo wORLd" -> "Hello World"
//   "" -> ""
//
// Return type: std::string
// Parameter: const std::string& text
//
// Hint: Track if you're at the start of a new word.
//       Use std::toupper() and std::tolower().
// Write the ENTIRE function below:
std::string titleCase(const std::string& text){
    std::string returnWord = text;
    bool newWord = false;
    for(size_t i = 0; i < text.length(); i++){
        if(text[i] == ' '){
            newWord = true;
            continue;
        } 
        if(newWord == true || i == 0){
            returnWord[i] = std::toupper(text[i]);
            newWord = false;
        } else {
            returnWord[i] = std::tolower(text[i]);
        }

    } 
    return returnWord;
}



// ================================================================
// PART D: REPORT GENERATION
// ================================================================

// ============================================================
// TODO 12: generateReport
// ============================================================
// Generate a formatted text analysis report.
// Use your other functions to gather the statistics!
//
// Expected format (example for "Hello World. How are you?"):
//
// === Text Analysis Report ===
// Characters: 25
// Words: 5
// Sentences: 2
// Vowels: 7
// Consonants: 10
// Average Word Length: 3.20
// Uppercase: 11.76%
// Longest Word: Hello
// Most Frequent: o
// ================================
//
// Notes:
// - Average Word Length: 2 decimal places
// - Uppercase percentage: 2 decimal places, followed by %
// - Most Frequent: just the character (handle '\0' as "N/A")
// - Use \n for newlines
//
// Return type: std::string
// Parameter: const std::string& text
//
// Hint for formatting doubles with 2 decimal places:
//   #include <sstream>
//   #include <iomanip>
//   std::ostringstream oss;
//   oss << std::fixed << std::setprecision(2) << value;
//   std::string formatted = oss.str();
//
// Write the ENTIRE function below:
std::string generateReport(const std::string& text){
   // For formatting doubles with 2 decimal places
    std::ostringstream avgStream, pctStream;
    avgStream << std::fixed << std::setprecision(2) << averageWordLength(text);
    pctStream << std::fixed << std::setprecision(2) << percentageUppercase(text);
    
    // Handle mostFrequentChar (could be '\0')
    char freqChar = mostFrequentChar(text);
    std::string freqStr = (freqChar == '\0') ? "N/A" : std::string(1, freqChar);
    return "=== Text Analysis Report ===\n"
           "Characters: " + std::to_string(text.length()) + "\n"
           "Words: " + std::to_string(countWords(text)) + "\n"
           "Sentences: " + std::to_string(countSentences(text)) + "\n"
           "Vowels: " + std::to_string(countVowels(text)) + "\n"
           "Consonants: " + std::to_string(countConsonants(text)) + "\n"
           "Average Word Length: " + avgStream.str() + "\n"
           "Uppercase: " + pctStream.str() + "%\n"
           "Longest Word: " + longestWord(text) + "\n"
           "Most Frequent: " + freqStr + "\n"
           "================================";
}


// ================================================================
// Main function - Test your implementations
// ================================================================
#ifndef TESTING
int main() {
    std::cout << "=== Project 1: Text Analyzer ===" << std::endl;
    std::cout << std::endl;

    std::string sample = "Hello World. How are you today?";
    std::string sample2 = " Hello World.";
    std::cout << "Sample text: \"" << sample << "\"" << std::endl;
    std::cout << std::endl;

    // Test Part A
    std::cout << "--- Part A: Basic Counting ---" << std::endl;
    std::cout << "Words: " << countWords(sample) << std::endl;
    std::cout << "Words: " << countWords(sample2) << std::endl;
    std::cout << "Sentences: " << countSentences(sample) << std::endl;
    std::cout << "Vowels: " << countVowels(sample) << std::endl;
    std::cout << "Consonants: " << countConsonants(sample) << std::endl;
    std::cout << "Avg Word Length: " << averageWordLength(sample) << std::endl;
    std::cout << "% Uppercase: " << percentageUppercase(sample) << std::endl;
    std::cout << std::endl;

    // Test Part B
    std::cout << "--- Part B: Analysis ---" << std::endl;
    std::cout << "Longest Word: " << longestWord(sample) << std::endl;
    std::cout << "Most Frequent: " << mostFrequentChar(sample) << std::endl;
    std::cout << std::endl;
    std::cout << "--- Part C: Transformations ---" << std::endl;
    std::cout << "Reversed: " << reverseWords(sample) << std::endl;
    std::cout << "Remove Extra Spaces: \"" << removeExtraSpaces("  Hello   World  ") << "\"" << std::endl;
    std::cout << "Title Case: " << titleCase("hELLO wORLD") << std::endl;
    /*

    // Test Part C
    std::cout << std::endl;

    // Test Part D
    std::cout << "--- Part D: Report ---" << std::endl;
    std::cout << generateReport(sample) << std::endl;
*/
    return 0;
}
#endif
