# Project 1: Text Analyzer

**Phase 1 Capstone Project**

Congratulations on completing Labs 1-5! This project combines everything you've learned into a practical text analysis tool.

---

## Assignment Overview

You will build a **Text Analyzer** that processes text and computes various statistics. This is similar to tools used in writing software, plagiarism detection, and natural language processing.

Your analyzer will:
- Count words, sentences, and characters
- Calculate averages and percentages
- Find specific patterns in text
- Generate formatted reports

---

## Skills Tested

| Lab | Concept | How It's Used |
|-----|---------|---------------|
| Lab 1 | I/O & Output | Formatted report generation |
| Lab 2 | Variables & Types | Counters, averages, percentages |
| Lab 3 | Control Flow | Loops, conditionals, pattern matching |
| Lab 4 | Functions | Modular design, pass-by-reference |
| Lab 5 | Strings & Arrays | Text processing, character analysis |

---

## Requirements

Implement **12 functions** in `Project.cpp`. Each function builds on concepts from the labs.

### Part A: Basic Counting (Labs 2, 3, 5)

1. **countWords** - Count the number of words in a string
   - Words are separated by spaces
   - Multiple spaces between words should still count correctly
   - Empty string returns 0

2. **countSentences** - Count the number of sentences
   - Sentences end with `.`, `!`, or `?`
   - Count each terminator as one sentence

3. **countVowels** - Count vowels (a, e, i, o, u - case insensitive)

4. **countConsonants** - Count consonants (letters that aren't vowels)

### Part B: Analysis Functions (Labs 3, 4)

5. **averageWordLength** - Calculate average word length
   - Return 0.0 if no words
   - Use your countWords function!

6. **percentageUppercase** - What percentage of letters are uppercase?
   - Return 0.0 if no letters
   - Only count letters (not spaces, punctuation, numbers)

7. **longestWord** - Find and return the longest word
   - If tie, return the first one found
   - Return empty string if no words

8. **mostFrequentChar** - Find the most common character (case-sensitive)
   - Ignore spaces
   - If tie, return the first one found
   - Return '\0' if string is empty or only spaces

### Part C: Text Transformation (Labs 4, 5)

9. **reverseWords** - Reverse the order of words (not the letters)
   - "Hello World" becomes "World Hello"
   - Preserve single spaces between words

10. **removeExtraSpaces** - Remove leading, trailing, and duplicate spaces
    - "  Hello   World  " becomes "Hello World"

11. **titleCase** - Convert to title case
    - First letter of each word uppercase, rest lowercase
    - "hELLO wORLD" becomes "Hello World"

### Part D: Report Generation (Labs 1, 4)

12. **generateReport** - Create a formatted analysis report
    - Takes text and returns a multi-line report string
    - Uses your other functions to gather statistics
    - See expected format below

---

## Function Signatures

All functions are specified with exact signatures. You must write the complete function.

```cpp
// Part A: Basic Counting
int countWords(const std::string& text);
int countSentences(const std::string& text);
int countVowels(const std::string& text);
int countConsonants(const std::string& text);

// Part B: Analysis
double averageWordLength(const std::string& text);
double percentageUppercase(const std::string& text);
std::string longestWord(const std::string& text);
char mostFrequentChar(const std::string& text);

// Part C: Transformation
std::string reverseWords(const std::string& text);
std::string removeExtraSpaces(const std::string& text);
std::string titleCase(const std::string& text);

// Part D: Report
std::string generateReport(const std::string& text);
```

---

## Expected Report Format

For the input: `"Hello World. How are you?"`

```
=== Text Analysis Report ===
Characters: 25
Words: 5
Sentences: 2
Vowels: 7
Consonants: 10
Average Word Length: 3.20
Uppercase: 11.76%
Longest Word: Hello
Most Frequent: o
================================
```

Notes:
- Average word length has 2 decimal places
- Percentage has 2 decimal places
- "Most Frequent" shows the character (not in quotes)

---

## Hints

### countWords
- A word exists between spaces (or at start/end)
- Be careful with multiple spaces: "Hello  World" is still 2 words
- Consider: if you're in a word and hit a space, you've finished a word

### averageWordLength
- Total characters in all words / number of words
- "Hello World" = (5 + 5) / 2 = 5.0
- Don't count spaces in the character count

### mostFrequentChar
- Use an array to count character frequencies
- ASCII characters go from 0-127
- `int counts[128] = {};` creates an array of zeros

### reverseWords
- Extract words into a vector first
- Then build the result string in reverse order

### removeExtraSpaces
- Build a new string character by character
- Track whether you just added a space

### generateReport
- Use `std::to_string()` to convert numbers to strings
- For formatting decimals, you can use string manipulation or:
  ```cpp
  #include <sstream>
  #include <iomanip>
  std::ostringstream oss;
  oss << std::fixed << std::setprecision(2) << value;
  std::string formatted = oss.str();
  ```

---

## Compilation & Testing

```bash
cd c:\Users\ofiel\code\cplusplus\Project01_TextAnalyzer

# Compile and run your code
g++ -std=c++17 -Wall -Wextra Project.cpp -o project
./project.exe

# Run the automated tests
g++ -std=c++17 -Wall -Wextra TestRunner.cpp -o test
./test.exe
```

---

## Grading Criteria (Self-Assessment)

| Category | Points | Description |
|----------|--------|-------------|
| Part A | 25 | Basic counting functions work correctly |
| Part B | 30 | Analysis functions handle edge cases |
| Part C | 25 | Transformations produce correct output |
| Part D | 10 | Report is properly formatted |
| Code Quality | 10 | Clean code, good variable names, no warnings |
| **Total** | **100** | |

### Edge Cases to Consider
- Empty strings
- Strings with only spaces
- Single word/character
- Multiple spaces between words
- Mixed case letters
- No vowels or no consonants

---

## Submission Checklist

Before considering this project complete:

- [ ] All 12 functions implemented
- [ ] All tests pass
- [ ] Code compiles with no warnings (`-Wall -Wextra`)
- [ ] Edge cases handled
- [ ] Code is readable and well-organized

---

## What's Next?

After completing Project 1, you're ready for **Phase 2: Memory & Pointers**!

Phase 2 covers the concepts that make C++ fundamentally different from Java:
- Pointers and memory addresses
- Dynamic memory allocation (new/delete)
- References vs pointers
- Smart pointers

Get ready - it's going to be challenging but rewarding!
