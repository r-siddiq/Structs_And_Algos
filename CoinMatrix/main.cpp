/*
 * Abstract: Dynamic program designed to maximize coin collection in an (n x m) matrix.
 * Name: Rahim Siddiq
 * Date: 10/14/2024
 */

#include <iostream>
#include <utility>
#include <vector>
using namespace std;

// Struct to store the results of coin collection
struct CoinCollectionResults {
    int maxCoins;  // Maximum number of coins that can be collected
    vector<vector<int>> coinValues;  // Matrix to store cumulative coin values
};

#define BLOCKED 2  // Value representing a blocked cell
#define NEW_BLOCKED -1  // Value representing a newly blocked cell during calculations

// Function prototypes
vector<vector<int>> getInputBoard();
CoinCollectionResults collectMaxCoins(vector<vector<int>> board);
int getMax(int a, int b);
vector<pair<int, int>> findOptimalPath(vector<vector<int>> coinValues);
void printOptimalPath(vector<pair<int, int>> path);

int main() {
    // Get the board input from the user
    vector<vector<int>> board = getInputBoard();
    // Collect the maximum coins and get the resulting coin values matrix
    CoinCollectionResults results = collectMaxCoins(board);
    // Print the maximum number of coins collected
    cout << "Max coins:" << results.maxCoins << endl;
    // Print the optimal path to collect the maximum coins
    printOptimalPath(findOptimalPath(results.coinValues));
    return 0;
}

// Function to get the input board from the user
vector<vector<int>> getInputBoard() {
    vector<vector<int>> board;
    int rows, cols;
    cin >> rows >> cols;  // Read the number of rows and columns
    board.resize(rows, vector<int>(cols));
    // Read the board values from user input
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            cin >> board[row][col];
        }
    }
    return board;
}

// Function to collect the maximum number of coins using dynamic programming
CoinCollectionResults collectMaxCoins(vector<vector<int>> board) {
    size_t rows = board.size();
    size_t cols = board[0].size();
    vector<vector<int>> coinValues(rows, vector<int>(cols, 0));
    // Initialize the first cell with the value from the board
    coinValues[0][0] = (board[0][0] == BLOCKED) ? NEW_BLOCKED : board[0][0];

    // Fill the first row
    for (int col = 1; col < cols; col++) {
        if (board[0][col] == BLOCKED || coinValues[0][col - 1] == NEW_BLOCKED) {
            coinValues[0][col] = NEW_BLOCKED;
        } else {
            coinValues[0][col] = coinValues[0][col - 1] + board[0][col];
        }
    }

    // Fill the first column
    for (int row = 1; row < rows; row++) {
        if (board[row][0] == BLOCKED || coinValues[row - 1][0] == NEW_BLOCKED) {
            coinValues[row][0] = NEW_BLOCKED;
        } else {
            coinValues[row][0] = coinValues[row - 1][0] + board[row][0];
        }
    }

    // Fill the rest of the cells
    for (int row = 1; row < rows; row++) {
        for (int col = 1; col < cols; col++) {
            if (board[row][col] == BLOCKED) {
                coinValues[row][col] = NEW_BLOCKED;
            } else {
                int fromTop = (coinValues[row - 1][col] == NEW_BLOCKED) ? NEW_BLOCKED : coinValues[row - 1][col];
                int fromLeft = (coinValues[row][col - 1] == NEW_BLOCKED) ? NEW_BLOCKED : coinValues[row][col - 1];
                if (fromTop == NEW_BLOCKED && fromLeft == NEW_BLOCKED) {
                    coinValues[row][col] = NEW_BLOCKED;
                } else {
                    coinValues[row][col] = getMax(fromTop, fromLeft) + board[row][col];
                }
            }
        }
    }

    // Store the results
    CoinCollectionResults results;
    results.maxCoins = (coinValues[rows - 1][cols - 1] == NEW_BLOCKED) ? 0 : coinValues[rows - 1][cols - 1];  // Handle case where bottom-right cell is blocked
    results.coinValues = coinValues;  // Store the entire coin values matrix
    return results;
}

// Function to return the maximum of two integers
int getMax(int a, int b) {
    return (a > b) ? a : b;
}

// Function to find the optimal path to collect the maximum coins
vector<pair<int, int>> findOptimalPath(vector<vector<int>> coinValues) {
    vector<pair<int, int>> path;
    size_t row = coinValues.size() - 1;
    size_t col = coinValues[0].size() - 1;

    // If the destination cell is blocked, return an empty path
    if (coinValues[row][col] == NEW_BLOCKED) {
        return path;
    }

    // Backtrack from the bottom-right cell to the top-left cell
    while (row > 0 || col > 0) {
        path.push_back(make_pair(row, col));
        if (row > 0 && col > 0) {
            // Choose the direction with the greater value: left is preferred if equal
            if (coinValues[row][col - 1] >= coinValues[row - 1][col]) {
                col--;
            } else {
                row--;
            }
        } else if (row > 0) {
            // If we're in the first column, move up
            row--;
        } else {
            // If we're in the first row, move left
            col--;
        }
    }
    // Add the starting cell (0,0)
    path.push_back(make_pair(0, 0));
    return path;
}

// Function to print the optimal path to collect the maximum coins
void printOptimalPath(vector<pair<int, int>> path) {
    if (path.empty()) {
        cout << "Path: No valid path" << endl;
        return;
    }
    cout << "Path:";
    // Print the path from the start to the end
    for (size_t i = path.size(); i-- > 0;) {
        cout << "(" << path[i].first + 1 << "," << path[i].second + 1 << ")";  // Print 1-based indices
        if (i > 0) {
            cout << "->";
        }
    }
    cout << endl;
}