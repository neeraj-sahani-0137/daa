#include <stdbool.h>
#include <stdio.h>

#define N 4

void printBoard(int board[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %s ", board[i][j] ? "Q" : ".");
        }
        printf("\n");
    }
    printf("\n");
}

bool isSafe(int board[N][N], int row, int col) {
    int i, j;

    // Check this row on left side
    for (i = 0; i < col; i++) {
        if (board[row][i]) {
            return false;
        }
    }

    // Check upper diagonal on left side
    for (i = row, j = col; i >= 0 && j >= 0; i--, j--) {
        if (board[i][j]) {
            return false;
        }
    }

    // Check lower diagonal on left side
    for (i = row, j = col; j >= 0 && i < N; i++, j--) {
        if (board[i][j]) {
            return false;
        }
    }

    return true;
}

bool solveNQueen(int board[N][N], int col) {
    // Base case: All queens are placed
    if (col >= N) {
        return true;
    }

    // Consider this column and try placing queen in all rows one by one
    for (int i = 0; i < N; i++) {
        if (isSafe(board, i, col)) {
            board[i][col] = 1; // Place queen

            // Recur to place rest of the queens
            if (solveNQueen(board, col + 1)) {
                return true;
            }

            board[i][col] = 0; // Backtrack
        }
    }

    return false;
}

int main() {
    int board[N][N] = {0};

    if (solveNQueen(board, 0)) {
        printBoard(board);
    } else {
        printf("Solution does not exist");
    }

    return 0;
}
