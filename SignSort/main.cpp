/*
 * Abstract: This program rearranges an array so that all negative numbers are placed
 *           Before positive numbers using two methods.
 * Name: Rahim Siddiq
 * Date: 10/01/2024
 */

#include <iostream>
#include <vector>

using namespace std;

// Function prototypes
void twoPointerPartition(vector<int>& arr);
void onePointerPartition(vector<int>& arr);

int main() {
    int n;
    cin >> n;
    vector<int> arr(n);

    // Reading input
    for (int i = 0; i < n; ++i) {
        cin >> arr[i];
    }

    // Make a copy of the original array for the second approach
    vector<int> arrCopy = arr;

    // Approach 1: Two pointer partition
    twoPointerPartition(arr);

    // Print the result for Approach 1
    for (int i = 0; i < arr.size(); ++i) {
        cout << arr[i];
        if (i != static_cast<int>(arr.size()) - 1) cout << " "; // Add space except after the last element
    }
    cout << endl;

    // Approach 2: One pointer partition
    onePointerPartition(arrCopy);

    // Print the result for Approach 2
    for (int i = 0; i < arrCopy.size(); ++i) {
        cout << arrCopy[i];
        if (i != static_cast<int>(arrCopy.size()) - 1) cout << " "; // Add space except after the last element
    }
    cout << endl;

    return 0;
}

// First Approach: Two-pointer partition method
void twoPointerPartition(vector<int>& arr) {
    int i = 0;
    size_t j = arr.size() - 1;

    while (i < j) {
        // Move i to the right until a positive number is found
        while (i < j && arr[i] < 0) i++;
        // Move j to the left until a negative number is found
        while (i < j && arr[j] >= 0) j--;

        // Swap arr[i] and arr[j]
        if (i < j) {
            swap(arr[i], arr[j]);
        }
    }
}

// Second Approach: One-pointer scanning method
void onePointerPartition(vector<int>& arr) {
    int i = 0;
    for (int j = 0; j < arr.size(); ++j) {
        if (arr[j] < 0) {
            swap(arr[i], arr[j]);
            i++; // Move i to the next positive number position
        }
    }
}