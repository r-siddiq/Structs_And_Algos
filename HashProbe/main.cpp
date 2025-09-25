/*
 * Abstract: Program implements a hash table and uses linear probing to resolve collisions.
 * It supports insertion, search, and dynamically resizes when load factor exceeds 0.5
 * Name: Rahim Siddiq
 * Date: 10/08/2024
 */

#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function prototypes
bool isPrime(int num); // Checks if a number is prime
int nextPrime(int n); // Finds the next prime number greater than n
void rehash(vector<int>& table, int& tableSize, int& elementCount); // Rehashes the hash table
void insert(vector<int>& table, int& tableSize, int& elementCount, int key); // Inserts a key into the hash table
void displayStatus(const vector<int>& table, int idx); // Displays the status of a specific index in the table
void search(const vector<int>& table, int tableSize, int key); // Searches for a key in the hash table
void tableSizeInfo(int tableSize); // Displays the current size of the hash table

int main() {
    int initialSize, commands;
    cin >> initialSize >> commands;

    int tableSize = initialSize;
    int elementCount = 0;
    vector<int> table(tableSize, -1); // Initialize the hash table with -1 (indicating empty slots)

    for (int i = 0; i < commands; i++) {
        string command;
        cin >> command;

        if (command == "insert") {
            int key;
            cin >> key;
            insert(table, tableSize, elementCount, key);
        } else if (command == "displayStatus") {
            int idx;
            cin >> idx;
            displayStatus(table, idx);
        } else if (command == "search") {
            int key;
            cin >> key;
            search(table, tableSize, key);
        } else if (command == "tableSize") {
            tableSizeInfo(tableSize);
        }
    }

    return 0;
}

// Function to check if a number is prime
bool isPrime(int num) {
    if (num <= 1) return false; // Numbers less than or equal to 1 are not prime
    if (num == 2) return true; // 2 is the only even prime number
    if (num % 2 == 0) return false; // Even numbers greater than 2 are not prime
    for (int i = 3; i <= sqrt(num); i += 2) { // Check divisibility from 3 to sqrt(num), skipping even numbers
        if (num % i == 0) return false; // If divisible, not a prime number
    }
    return true; // Number is prime
}

// Function to find the next prime number
int nextPrime(int n) {
    n++; // Start checking from the next number
    while (!isPrime(n)) { // Continue until a prime number is found
        n++;
    }
    return n;
}

// Function to rehash the table when load factor exceeds 0.5
void rehash(vector<int>& table, int& tableSize, int& elementCount) {
    int oldSize = tableSize;
    tableSize = nextPrime(tableSize * 2); // Find the next prime number greater than double the current size
    vector<int> oldTable = table; // Store the old table
    table.assign(tableSize, -1); // Create a new table with updated size, initialized to -1
    elementCount = 0;

    // Reinsert all existing keys into the new table
    for (int i = 0; i < oldSize; i++) {
        if (oldTable[i] != -1) { // Only reinsert non-empty slots
            insert(table, tableSize, elementCount, oldTable[i]);
        }
    }
}

// Function to insert a key using linear probing
void insert(vector<int>& table, int& tableSize, int& elementCount, int key) {
    // Calculate initial index using modulo operation
    int idx = key % tableSize;
    // Use linear probing to find an empty slot
    while (table[idx] != -1) {
        idx = (idx + 1) % tableSize; // Move to the next slot, wrap around if necessary
    }
    table[idx] = key; // Insert the key into the found slot
    elementCount++;

    // Then, check if rehashing is needed
    if ((double)elementCount / tableSize > 0.5) { // Rehash if load factor exceeds 0.5
        rehash(table, tableSize, elementCount);
    }
}

// Function to display the status of a table entry
void displayStatus(const vector<int>& table, int idx) {
    if (idx < 0 || idx >= table.size()) { // Check if the index is out of bounds
        cout << "Invalid index" << endl;
        return;
    }
    if (table[idx] == -1) { // If the slot is empty
        cout << "Empty" << endl;
    } else { // If the slot contains a key
        cout << table[idx] << endl;
    }
}

// Function to search for a key in the table
void search(const vector<int>& table, int tableSize, int key) {
    int idx = key % tableSize; // Calculate initial index using modulo operation
    int originalIdx = idx; // Store the original index to detect cycles
    while (table[idx] != -1) { // Continue searching until an empty slot is found
        if (table[idx] == key) { // If the key is found
            cout << key << " Found" << endl;
            return;
        }
        idx = (idx + 1) % tableSize; // Move to the next slot, wrap around if necessary
        if (idx == originalIdx) break; // If we return to the original index, the key is not in the table
    }
    cout << key << " Not found" << endl; // Key not found
}

// Function to display the current size of the table
void tableSizeInfo(int tableSize) {
    cout << tableSize << endl; // Output the current size of the hash table
}