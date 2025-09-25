/*
 * Abstract: Program reads integer input from user and sorts values in ascending user and outputs values to user.
 *           Consecutive numbers are expressed as ranges seperated by "-".
 * Name: Rahim Siddiq
 * Date: 09/16/2024
 */

#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main()
{
    int nElements;
    cin >> nElements;

    // Value unknown at runtime becomes size of input n
    vector<int> values(nElements);

    // Fill in index values from user into array of size nElements
    for (int i = 0; i < nElements; ++i) {
        cin >> values[i];
    }

    // Sort the vector in ascending order
    sort(values.begin(), values.end());

    // Display values in the required format
    for (int i = 0; i < nElements; ++i) {
        // Set a variable to follow starting value
        int start = values[i];
        // Iterate index while values are consecutive
        while (i < nElements - 1 && values[i] + 1 == values[i + 1]) {
            i++;
        }
        // If the number is not consecutive set index to end
        int end = values[i];
        // If its only one number start==end if consecutive it is a range output start - end
        if (start == end) {
            cout << start;
        } else {
            cout << start << "-" << end;
        }
        // Print a space after numbers and ranges if it's not the last element
        if (i < nElements - 1) {
            cout << " ";
        }
    }
    cout << endl;

    return 0;
}