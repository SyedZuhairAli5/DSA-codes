
#include <iostream>
using namespace std;

int maze[4][4] = {
    {1, 0, 0, 0},
    {1, 1, 0, 1},
    {1, 1, 0, 0},
    {0, 1, 1, 1}
};

int solMatrix[4][4] = {0};

bool ratInAMaze(int row, int col) {
    // Check boundaries
    if (row < 0 || col < 0 || row >= 4 || col >= 4)
        return false;

    // Check blocked or already visited cells
    if (maze[row][col] == 0 || maze[row][col] == 2)
        return false;

    // Destination reached!
    if (row == 3 && col == 3) {
        solMatrix[row][col] = 1;
        return true;
    }

    // Mark current cell as visited
    int ogInt = maze[row][col];
    maze[row][col] = 2;

    // Explore all four directions
    bool oneFound =
        ratInAMaze(row + 1, col) ||
        ratInAMaze(row - 1, col) ||
        ratInAMaze(row, col + 1) ||
        ratInAMaze(row, col - 1);

    // Include this cell if it leads to the destination
    if (oneFound) {
        solMatrix[row][col] = 1;
    }

    // Restore original maze value
    maze[row][col] = ogInt;

    return oneFound;
}

void printSol() {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            cout << solMatrix[i][j] << " ";
        }
        cout << endl;
    }
}

int main() {
    if (ratInAMaze(0, 0)) {
        cout << "Path found!" << endl << endl;
        printSol();
    } else {
        cout << "No path found!" << endl;
    }

    return 0;
}
