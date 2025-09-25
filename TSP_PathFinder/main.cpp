/*
 * Abstract: reads an input graph data from a user. Then, presents a path for the travelling salesman problem (TSP).
 * Name: Rahim Siddiq
 * Date: 09/16/2024
 */

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>

using namespace std;

int main() {
    int num_vertices, num_edges, start_vertex; // Number of vertices, edges, and starting vertex
    cin >> num_vertices >> num_edges;          // Read number of vertices and edges / input 1&2

    // Create an adjacency matrix initialized with -1 (no edge)
    // Using vectors rather than arrays to avoid manual allocation, sizing considerations, and passing pointers
    vector<vector<int>> matrix(num_vertices, vector<int>(num_vertices, -1));

    // Read edges and fill the adjacency matrix that will hold the traversal cost between vertices
    for (int i = 0; i < num_edges; ++i) {
        int source_vertex, dest_vertex, edge_cost;
        cin >> source_vertex >> dest_vertex >> edge_cost;
        matrix[source_vertex][dest_vertex] = edge_cost; // Set edge cost in the matrix
    }

    cin >> start_vertex; // Read the starting vertex / Input 3

    // Prepare a list of vertices to permute, excluding the starting vertex
    vector<int> vertices_to_permute;
    for (int i = 0; i < num_vertices; ++i) {
        if (i != start_vertex)
            vertices_to_permute.push_back(i);   // Add to vector at the end
    }

    int minimum_cost = INT_MAX; // Initialize minimum cost
    vector<int> optimal_path;   // Vector to store the optimal path

    // Generate all permutations of the vertices to permute
    do {
        int current_cost = 0;              // Initialize current cost
        int current_vertex = start_vertex; // Start from the starting vertex
        bool path_valid = true;            // Flag to check if the path is valid
        vector<int> current_path = {start_vertex}; // Initialize the current path

        // Traverse the current permutation
        for (int next_vertex : vertices_to_permute) {
            // Check if there is an edge from current_vertex to next_vertex
            if (matrix[current_vertex][next_vertex] != -1) {
                current_cost += matrix[current_vertex][next_vertex]; // Add edge cost
                current_vertex = next_vertex;                        // Move to next vertex
                current_path.push_back(current_vertex);              // Add to path
            } else {
                path_valid = false; // No edge exists; path is invalid
                break;              // Exit loop early
            }
        }

        // Check if the path is valid and there is an edge back to the starting vertex
        if (path_valid && matrix[current_vertex][start_vertex] != -1) {
            current_cost += matrix[current_vertex][start_vertex]; // Add cost to return to start
            current_path.push_back(start_vertex);                 // Complete the cycle

            // Update minimum cost and optimal path if current cost is lower
            if (current_cost < minimum_cost) {
                minimum_cost = current_cost;
                optimal_path = current_path;
            }
        }
      // Continue to the next permutation
    } while (next_permutation(vertices_to_permute.begin(), vertices_to_permute.end()));

    // Output the result
    if (optimal_path.empty()) {
        cout << "Path:" << endl;
        cout << "Cost:-1" << endl; // No valid TSP path found
    } else {
        cout << "Path:";
        for (size_t i = 0; i < optimal_path.size(); ++i) {
            cout << optimal_path[i];
            if (i + 1 < optimal_path.size())
                cout << "->";
        }
        cout << endl;
        cout << "Cost:" << minimum_cost << endl;
    }

    return 0;
}