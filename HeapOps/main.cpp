/*
 * Abstract: Program implements a heap structure and allows for operations like insert, delete max element,
 * and heap validation.
 * Name: Rahim Siddiq
 * Date: 10/07/2024
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <climits>

using namespace std;

// Function prototypes
void executeCommands(vector<int>& heap, int commandCount);
void heapifyUp(vector<int>& heap, size_t index);
void heapifyDown(vector<int>& heap, size_t index);
void insert(vector<int>& heap, int value);
void deleteMax(vector<int>& heap);
int getMax(const vector<int>& heap);
void display(const vector<int>& heap);
bool isMaxHeap(const vector<int>& heap);
void buildMaxHeap(vector<int>& heap);

int main() {
    int n;
    cin >> n; // Read the number of elements in the heap
    vector<int> elements(n);
    for (int i = 0; i < n; ++i) {
        cin >> elements[i]; // Read each element into the vector
    }

    // Check if the given elements form a max heap and print the result
    if (isMaxHeap(elements)) {
        cout << "This is a heap." << endl;
    } else {
        cout << "This is NOT a heap." << endl;
        // Start from the last non-leaf node and heapify down to build the max heap
        buildMaxHeap(elements);
    }

    int commandCount;
    cin >> commandCount; // Read the number of commands to be executed
    executeCommands(elements, commandCount); // Execute the commands

    return 0;
}

// Function to maintain the max-heap property from bottom to top
void heapifyUp(vector<int>& heap, size_t index) {
    // Continue until the current node is not the root and is greater than its parent
    while (index != 0 && heap[(index - 1) / 2] < heap[index]) {
        swap(heap[index], heap[(index - 1) / 2]); // Swap current node with its parent
        index = (index - 1) / 2; // Move up to the parent's index
    }
}

// Function to maintain the max-heap property from top to bottom
void heapifyDown(vector<int>& heap, size_t index) {
    size_t largest = index; // Assume current index is the largest
    size_t leftChild = 2 * index + 1; // Get left child index
    size_t rightChild = 2 * index + 2; // Get right child index

    // Check if left child exists and is greater than the current largest
    if (leftChild < heap.size() && heap[leftChild] > heap[largest]) {
        largest = leftChild;
    }

    // Check if right child exists and is greater than the current largest
    if (rightChild < heap.size() && heap[rightChild] > heap[largest]) {
        largest = rightChild;
    }

    // If the largest is not the current index, swap and continue heapifying down
    if (largest != index) {
        swap(heap[index], heap[largest]);
        heapifyDown(heap, largest);
    }
}

// Function to insert a new value into the heap
void insert(vector<int>& heap, int value) {
    heap.push_back(value); // Add the new value at the end of the heap
    heapifyUp(heap, heap.size() - 1); // Restore the max-heap property by heapifying up
}

// Function to delete the maximum value (root) from the heap
void deleteMax(vector<int>& heap) {
    if (heap.size() == 0) return; // If the heap is empty, do nothing
    heap[0] = heap.back(); // Replace the root with the last element
    heap.pop_back(); // Remove the last element
    heapifyDown(heap, 0); // Restore the max-heap property by heapifying down
}

// Function to get the maximum value (root) of the heap
int getMax(const vector<int>& heap) {
    if (heap.size() == 0) return INT_MIN; // Return a sentinel value if the heap is empty
    return heap[0]; // Return the root value
}

// Function to display all elements of the heap
void display(const vector<int>& heap) {
    for (int i = 0; i < heap.size(); ++i) {
        cout << heap[i];
        if (i < heap.size() - 1) cout << " ";
    }
    cout << endl;
}

// Function to build a max heap from an unsorted vector
void buildMaxHeap(vector<int>& heap) {
    for (int i = static_cast<int>((heap.size() / 2) - 1); i >= 0; i--) {
        heapifyDown(heap, static_cast<size_t>(i));
    }
}

// Function to check if the current heap is a max heap
bool isMaxHeap(const vector<int>& heap) {
    // Iterate through all non-leaf nodes and check if they satisfy the max-heap property
    for (int i = 0; i <= (heap.size() - 2) / 2; ++i) {
        if (heap[i] < heap[2 * i + 1] || (2 * i + 2 < heap.size() && heap[i] < heap[2 * i + 2])) {
            return false; // If any node violates the max-heap property, return false
        }
    }
    return true; // If all nodes satisfy the max-heap property, return true
}

// Function to execute commands on the heap
void executeCommands(vector<int>& heap, int commandCount) {
    while (commandCount--) {
        string command;
        cin >> command; // Read the command
        if (command == "displayMax") {
            if (heap.empty()) {
                cout << "Heap is empty" << endl;
            } else {
                cout << getMax(heap) << endl;
            }
        } else if (command == "insert") {
            int value;
            cin >> value; // Read the value to be inserted
            insert(heap, value); // Insert the value into the heap
        } else if (command == "deleteMax") {
            deleteMax(heap); // Delete the maximum value from the heap
        } else if (command == "display") {
            display(heap); // Display all elements of the heap
        }
    }
}