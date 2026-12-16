
#include <stdio.h>

#define K 8

int count = 0;

int canPlace(int board[K][K], int row, int col) {
    int i, j;

    for (i = 0; i < row; i++) {
        if (board[i][col] == 1) {
            return 0;
        }
    }

    for (i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--) {
        if (board[i][j] == 1) {
            return 0;
        }
    }

    for (i = row - 1, j = col + 1; i >= 0 && j < K; i--, j++) {
        if (board[i][j] == 1) {
            return 0;
        }
    }

    return 1;
}

void printBoard(int board[K][K]) {
    int i, j;

    for (i = 0; i < K; i++) {
        for (j = 0; j < K; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    printf("\n");
}

void solveBruteForce(int board[K][K], int row) {
    int col;

    if (row == K) {
        count++;

        return;
    }

    for (col = 0; col < K; col++) {
        if (canPlace(board, row, col)) {
            board[row][col] = 1;

            solveBruteForce(board, row + 1);

            board[row][col] = 0;
        }
    }
}

int main() {
    int board[K][K] = {0};

    solveBruteForce(board, 0);

    printf("Колличество решений: %d\n", count);

    return 0;
}
