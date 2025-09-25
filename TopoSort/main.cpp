/*
 * Abstract: Program topologically sorts vectors on a directed acyclic graph using Kahn's Algorithm.
 * Name: Rahim Siddiq
 * Date: 10/01/2024
 */

// Including necessary header files
#ifdef _MSC_VER
  #include <iostream>
  #include <vector>
  #include <queue>
  #include <stack>
  #include <set>
  #include <map>
  #include <unordered_map>
  #include <unordered_set>
  #include <algorithm>
  #include <numeric>
  #include <functional>
  #include <string>
  #include <limits>
#else
  #include <bits/stdc++.h>
#endif
using namespace std;

// Function prototypes
vector<int> topologicalSort(vector<vector<int>>& adj, int V);
void printIndegree(const vector<vector<int>>& adj, int V);

int main() {
    // Reading the input
    int V, E;
    cin >> V >> E;

    vector<vector<int>> adj(V);

    // Reading the edges and constructing the adjacency list
    for (int i = 0; i < E; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
    }

    // Print indegree information
    printIndegree(adj, V);

    // Performing topological sort
    vector<int> result = topologicalSort(adj, V);

    // Outputting the topological order or "No Order" if the graph has a cycle
    if (!result.empty()) {
        cout << "Order:";
        for (int i = 0; i < result.size(); ++i) {
            cout << result[i];
            if (i != result.size() - 1) cout << "->"; // Avoid trailing arrow
        }
        cout << endl;
    } else {
        cout << "No Order:" << endl;
    }

    return 0;
}

// Function to print the indegree of each vertex
void printIndegree(const vector<vector<int>>& adj, int V) {
    vector<int> indegree(V, 0);

    for (int i = 0; i < V; i++) {
        for (auto it : adj[i]) {
            indegree[it]++;
        }
    }

    for (int i = 0; i < V; ++i) {
        cout << "In-degree[" << i << "]:" << indegree[i] << endl;
    }
}

// Kahn's Algorithm for Topological Sorting with Manual Sorting Block
vector<int> topologicalSort(vector<vector<int>>& adj, int V) {
    // Vector to store indegree of each vertex
    vector<int> indegree(V, 0);

    // Calculate the indegree of each vertex
    for (int i = 0; i < V; i++) {
        for (auto it : adj[i]) {
            indegree[it]++;
        }
    }

    // Queue to store vertices with indegree 0
    queue<int> q;
    for (int i = 0; i < V; i++) {
        if (indegree[i] == 0) {
            q.push(i);
        }
    }

    vector<int> result;

    // Kahn's algorithm for topological sorting
    while (!q.empty()) {
        // Gather all elements from the queue and sort them
        vector<int> temp;
        while (!q.empty()) {
            temp.push_back(q.front());
            q.pop();
        }
        sort(temp.begin(), temp.end()); // Sort by vertex index

        // Process sorted vertices in order
        for (int node : temp) {
            result.push_back(node);

            // Decrease indegree of adjacent vertices
            for (auto it : adj[node]) {
                indegree[it]--;
                if (indegree[it] == 0) {
                    q.push(it);
                }
            }
        }
    }

    // Check if the result size matches the number of vertices
    if (result.size() != V) {
        return {};
    }

    return result;
}