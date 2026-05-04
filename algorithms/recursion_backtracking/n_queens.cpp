/*
 * N-Queens (backtracking)
 *
 * Description: Place N queens on an N x N board so that no two queens
 *              share a row, column, or diagonal. Backtracking explores
 *              one row at a time, trying every column and pruning as
 *              soon as it sees a conflict.
 * Use cases:   Canonical backtracking demo; same skeleton drives Sudoku
 *              solvers, graph coloring, and constraint-satisfaction
 *              search in general.
 * Time complexity: roughly O(N!) in the worst case (much better with
 *                  pruning).
 * Space complexity: O(N) for recursion + the column tracker.
 *
 * Interview notes:
 *  - Tracking three boolean arrays (column, "/" diagonal, "\" diagonal)
 *    makes the conflict check O(1). The trick: cells on the same "/"
 *    diagonal share row + col; cells on the same "\" diagonal share
 *    row - col (offset by N - 1 to keep it non-negative).
 *  - Asking only for the *count* of solutions is faster than printing
 *    every board.
 */

#include <iostream>

const int MAX_N = 12;

// queenColumnInRow[r] stores the column where the queen of row r is placed.
static int queenColumnInRow[MAX_N];
static bool columnUsed[MAX_N];
static bool diagonalSlashUsed[2 * MAX_N];      // "/" diagonals: row + col.
static bool diagonalBackslashUsed[2 * MAX_N];  // "\" diagonals: row - col + N - 1.
static int solutionCount = 0;
static int boardSize = 0;

/*
 * printBoard
 *  Print the current placement as an N x N grid of '.' and 'Q'.
 *  Time complexity: O(N^2).
 */
void printBoard() {
    for (int row = 0; row < boardSize; row = row + 1) {
        for (int col = 0; col < boardSize; col = col + 1) {
            if (queenColumnInRow[row] == col) {
                std::cout << "Q ";
            } else {
                std::cout << ". ";
            }
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

/*
 * solve
 *  Try to place a queen in each row, recursing on success.
 *  Time complexity: O(N!) worst case (with heavy pruning in practice).
 */
void solve(int row) {
    // Base case: every row is filled, we have a complete board.
    if (row == boardSize) {
        solutionCount = solutionCount + 1;
        // Only print the first few solutions to keep the output readable.
        if (solutionCount <= 2) {
            std::cout << "solution #" << solutionCount << ":" << std::endl;
            printBoard();
        }
        return;
    }

    for (int col = 0; col < boardSize; col = col + 1) {
        // Compute the diagonal indices for this candidate cell.
        int slashIndex = row + col;
        int backslashIndex = row - col + (boardSize - 1);

        // Prune: skip any cell whose column or diagonal is already attacked.
        if (columnUsed[col] || diagonalSlashUsed[slashIndex]
            || diagonalBackslashUsed[backslashIndex]) {
            continue;
        }

        // Place the queen and mark its threats.
        queenColumnInRow[row] = col;
        columnUsed[col] = true;
        diagonalSlashUsed[slashIndex] = true;
        diagonalBackslashUsed[backslashIndex] = true;

        solve(row + 1);

        // Backtrack: undo every mark we just made before trying the next col.
        columnUsed[col] = false;
        diagonalSlashUsed[slashIndex] = false;
        diagonalBackslashUsed[backslashIndex] = false;
    }
}

/*
 * solveNQueens
 *  Reset state and run the search for a given board size.
 */
void solveNQueens(int n) {
    boardSize = n;
    solutionCount = 0;
    for (int i = 0; i < MAX_N; i = i + 1) {
        queenColumnInRow[i] = -1;
        columnUsed[i] = false;
    }
    for (int i = 0; i < 2 * MAX_N; i = i + 1) {
        diagonalSlashUsed[i] = false;
        diagonalBackslashUsed[i] = false;
    }
    solve(0);
    std::cout << "total solutions for n=" << n << " : " << solutionCount << std::endl;
}

// --- DEMO ---
int main() {
    solveNQueens(4);
    solveNQueens(8);
    return 0;
}
