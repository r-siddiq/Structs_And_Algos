/*
 * Abstract: Program reads input numbers from a user and displays the closest distance between two numbers among all
 *           input numbers.
 * Name: Rahim Siddiq
 * Date: 09/09/2024
*/

#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

int main()
{
    // Declare integer variables
    int num_int, distance, min_distance, pair_count=0;
    // Declare pointers because values are not known at runtime
    int *numbers, *n1, *n2;

    cin >> num_int;

    // Dynamic allocation
    numbers = new int[num_int];

    // Read from input and place values in array
    for (int i = 0; i < num_int; i++) {
        cin >> numbers[i];
    }

    // Sorting here will reduce loop complexity
    sort(numbers, numbers + num_int);

    // Dynamic allocations for variables to hold pairs with minimum distance
    n1 = new int[num_int];
    n2 = new int[num_int];

    // Set min_distance to first pair, store index values and increment pair_count
    min_distance = abs(numbers[1] - numbers[0]);
    n1[pair_count] = numbers[0];
    n2[pair_count] = numbers[1];
    pair_count++;

    // Loop through sorted array to find pairs with minimum distance
    for (int i = 1; i < num_int - 1; ++i) {
        distance = abs(numbers[i + 1] - numbers[i]);
        if (distance < min_distance) {
            min_distance = distance;
            pair_count = 0;
            n1[pair_count] = numbers[i];
            n2[pair_count] = numbers[i + 1];
            pair_count++;
        } else if (distance == min_distance) {
            n1[pair_count] = numbers[i];
            n2[pair_count] = numbers[i + 1];
            pair_count++;
        }
    }

    // Output the minimum and display the pair(s) with min distances
    cout << "Min Distance:" << min_distance << endl;
    for (int i = 0; i < pair_count; ++i) {
        cout << "Pair:" << n1[i] << " " << n2[i] << endl;
    }

    // Free dynamically allocated memory
    delete[] numbers;
    delete[] n1;
    delete[] n2;

    return 0;
}