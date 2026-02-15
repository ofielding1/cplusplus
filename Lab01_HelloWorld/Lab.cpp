#include <iostream>
#include <string>

// This is Lab 1: Your first C++ program!
//
// In C++, we need to include headers to use standard library features.
// #include <iostream> gives us std::cout for printing
// #include <string> gives us std::string for text

int main() {
    // Welcome to C++! This main() function is where your program starts.
    // Unlike Java, there's no class wrapper - main() can be a standalone function.

    // ============================================================
    // TODO 1: Print "Hello, C++!" to the console
    // ============================================================
    // In C++, we use std::cout (console out) to print
    // Use: std::cout << "your text here" << std::endl;
    //
    // std::cout = standard output stream
    // << = insertion operator (puts data into the stream)
    // std::endl = end line (like \n but flushes the buffer)

    // Write your code here:
    std::cout << "Hello, C++!" << std::endl;



    // ============================================================
    // TODO 2: Print "Welcome to Lab 1" on a new line
    // ============================================================
    // Write another std::cout statement

    // Write your code here:
    std::cout << "Welcome to Lab 1" << std::endl;



    // ============================================================
    // TODO 3: Create a string variable and print it
    // ============================================================
    // In C++: std::string name = "your name";
    // Then print it with: std::cout << name << std::endl;
    //
    // Note: In C++, you need to specify the full name std::string
    // unless you use "using namespace std;" (we'll avoid that for now)

    // Write your code here:
    std::string myName = "Owen Fielding";  // Replace the empty string with your name!
    std::cout << myName << std::endl;




    // ============================================================
    // TODO 4: Print a number
    // ============================================================
    // Create an int variable with value 2025 and print it
    // C++ syntax: int year = 2025;
    // Then: std::cout << year << std::endl;

    // Write your code here:
    int year = 2025;
    std::cout << year << std::endl;



    // ============================================================
    // TODO 5: Print a message combining text and a variable
    // ============================================================
    // You can chain multiple << operators:
    // std::cout << "Text " << variable << " more text" << std::endl;
    //
    // Print: "I am learning C++ in 2025!"
    // Use your year variable from TODO 4

    // Write your code here:
    std::cout << "I am learning C++ in " << year << std::endl;



    return 0;  // Return 0 to indicate successful completion
    // In C++, main() returns an int - 0 means success
}
