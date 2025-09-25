// A sample C++ program to display all permutations of an array
// using STL algorithm.
// Original code: https://www.geeksforgeeks.org/all-permutations-of-an-array-using-stl-in-c/


#include <iostream>
#include <algorithm>
using namespace std; 

// A function to display an array's content
void display(int a[], int n) 
{ 
	for (int i = 0; i < n; i++) 
	{ 
		cout << a[i] << " "; 
	} 
	cout << endl; 
} 


// A function to identify all permutations 
void find_permutations(int a[], int n) 
{ 
	// Sort the given array first.
	sort(a, a + n); 

	// Find all possible permutations 
	do 
	{ 
		display(a, n); 
	} while (next_permutation(a, a + n)); 
} 

// Driver code
// int main() 
// { 

// 	int a[] = {1, 2, 3}; 
// 	int array_size = 3; 

// 	cout << "========= Permutations =========\n"; 
// 	find_permutations(a, array_size);
// 	cout << "========= Done =========" << endl;

// 	return 0; 
// }