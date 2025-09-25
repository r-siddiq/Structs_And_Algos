/*
 * Abstract: checks if an input string is a palindrome or not. Ignores case and symbol inputs.
 * Name: Rahim Siddiq
 * Date: 09/09/2024
*/

#include <iostream>
#include <string>
#include <cctype>

using namespace std;

// Fuction prototype for isPalindrome
bool isPalindrome(const string& str);

int main() {
    string input;
    // Using getline to read string(including spaces) and storing value in input
    getline(cin, input);

    // Calling isPalindrome to parse string. Based on the result output the appropriate message
    if (isPalindrome(input)) {
        cout << "TRUE";
    } else {
        cout << "FALSE";
    }

    return 0;
}

// Function to determine if string is a palindrome
bool isPalindrome(const string& str) {
    // Using 2 variables to work from both ends of the string
    size_t left = 0;
    size_t right = str.length() - 1;

    // Loop compares characters from each end of the string ignoring non-alphanumeric characters
    while (left < right) {
        // Advance left index to the next alphanumeric character maintaining index sync
        while (left < right && !isalnum(str[left])) {
            left++;
        }
        // Advance right index to the next alphanumeric character maintaining index sync
        while (left < right && !isalnum(str[right])) {
            right--;
        }
        // Ignore case in comparisson and return false if characters are mismatched
        if (tolower(str[left]) != tolower(str[right])) {
            return false;
        }
        // Move both indices towards eachoter
        left++;
        right--;
    }
    // No mismatch found, string is a palindrome, return true
    return true;
}