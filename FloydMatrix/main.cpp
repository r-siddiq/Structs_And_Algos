/*
 * Abstract: Program implements Floyd's Algorithm to solve the all-pairs shortest path problem
 * Name: Rahim Siddiq
 * Date: 10/14/2024
 */

#include <iostream>
#include <vector>
#include <limits>
using namespace std;

// Use a large finite sentinel (avoid macro clash with INFINITY and overflow on addition)
constexpr int INF = std::numeric_limits<int>::max() / 4;

vector<vector<int>> readInputMatrix();
void printMatrix(const vector<vector<int>> &matrix);
void floydWarshall(vector<vector<int>> &graph);

int main()
{
    vector<vector<int>> graph = readInputMatrix();
    floydWarshall(graph);
    printMatrix(graph);
    return 0;
}

vector<vector<int>> readInputMatrix()
{
    int vertexCount;
    cin >> vertexCount;

    vector<vector<int>> graph(vertexCount, vector<int>(vertexCount));
    for (int i = 0; i < vertexCount; i++)
    {
        for (int j = 0; j < vertexCount; j++)
        {
            cin >> graph[i][j];
            // Treat -1 in the input as "no edge" -> INF sentinel
            if (graph[i][j] == -1)
            {
                graph[i][j] = INF;
            }
        }
    }
    return graph;
}

void printMatrix(const vector<vector<int>> &matrix)
{
    for (int i = 0; i < static_cast<int>(matrix.size()); i++)
    {
        for (int j = 0; j < static_cast<int>(matrix[i].size()); j++) {
            if (matrix[i][j] >= INF)  // unreachable
                cout << -1;
            else
                cout << matrix[i][j];
            if (j != static_cast<int>(matrix[i].size()) - 1)
                cout << " ";
        }
        if (i != static_cast<int>(matrix.size()) - 1)
            cout << endl;
    }
    cout << endl;
}

void floydWarshall(vector<vector<int>> &graph)
{
    const int n = static_cast<int>(graph.size());
    for (int k = 0; k < n; k++)
    {
        for (int i = 0; i < n; i++)
        {
            // Skip rows that are entirely unreachable via k early (optional micro-opt)
            if (graph[i][k] >= INF) continue;

            for (int j = 0; j < n; j++)
            {
                if (graph[k][j] >= INF) continue;

                int newDistance = graph[i][k] + graph[k][j]; // safe from overflow due to INF choice
                if (newDistance < graph[i][j])
                {
                    graph[i][j] = newDistance;
                }
            }
        }
    }
}