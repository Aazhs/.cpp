#include <iostream>
using namespace std;

const int N = 4;

bool isSafe(int grid[N][N], int row, int col, int num) {

    for (int i = 0; i < N; i++) {
        if (grid[row][i] == num || grid[i][col] == num) {
            return false;
        }
    }

    int boxRow = row - row % 2;
    int boxCol = col - col % 2;
    for (int i = boxRow; i < boxRow + 2; i++) {
        for (int j = boxCol; j < boxCol + 2; j++) {
            if (grid[i][j] == num) {
                return false;
            }
        }
    }
    return true;
}

bool solve(int grid[N][N], int row, int col) {

    if (row == N) {
        return true;
    }

    int nextRow = (col == N - 1) ? row + 1 : row;
    int nextCol = (col == N - 1) ? 0 : col + 1;

    if (grid[row][col] != 0) {

        return solve(grid, nextRow, nextCol);
    }

    for (int num = 1; num <= N; num++) {
        if (isSafe(grid, row, col, num)) {

            grid[row][col] = num;

            bool solved = solve(grid, nextRow, nextCol);

            if (solved) {
                return true;
            }

            grid[row][col] = 0;
        }
    }
    return false;
}

int main() {
    int grid[N][N];

    cout << "Enter " << N * N << " numbers (0 for an empty cell, 1-" << N << " otherwise):\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> grid[i][j];
        }
    }

    bool solved = solve(grid, 0, 0);

    if (solved) {
        cout << "\nSolution:\n";
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                cout << grid[i][j] << " ";
            }
            cout << "\n";
        }
    } else {
        cout << "\nNo solution exists.\n";
    }

    return 0;
}
