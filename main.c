
#include <stdio.h>

#define MAX 20

int countBruteForce = 0;

int S[MAX] = {0};
int R[2 * MAX - 1] = {0};
int L[2 * MAX - 1] = {0};
int Q[MAX];

int countKostyuk = 0;

void printBoard(int board[MAX][MAX], int K, int number) {
    int i, j;

    printf("\nРешение №%d:\n", number);

    for (i = 0; i < K; i++) {
        for (j = 0; j < K; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}
int canPlace(int board[MAX][MAX], int row, int col, int K) {
    int i, j;

    for (i = 0; i < row; i++) {
        if (board[i][col] == 1) {
            return 0;
        }
    }

    for (i = row - 1, j = col - 1;
         i >= 0 && j >= 0; i--, j--) {
        if (board[i][j] == 1) {
            return 0;
        }
    }

    for (i = row - 1, j = col + 1;
         i >= 0 && j < K; i--, j++) {
        if (board[i][j] == 1) {
            return 0;
        }
    }

    return 1;
}

//полный перебор
void solveBruteForce(int board[MAX][MAX], int row, int K) {
    int col;

    if (row == K) {
        countBruteForce++;
        printBoard(board, K, countBruteForce);
        return;
    }

    for (col = 0; col < K; col++) {
        if (canPlace(board, row, col, K)) {
            board[row][col] = 1;

            solveBruteForce(board, row + 1, K);

            board[row][col] = 0;
        }
    }
}

void printKostyukBoard(int K, int number) {
    int i, j;

    printf("\nРешение %d:\n", number);

    for (i = 0; i < K; i++) {
        for (j = 0; j < K; j++) {
            if (Q[i] == j) {
                printf("1 ");
            }
            else {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

//метод Костюка
void queen(int j, int K) {
    int i;

    for (i = 0; i < K; i++) {
        if (S[i] == 0 &&
            R[j - i + K - 1] == 0 &&
            L[j + i] == 0) {

            S[i] = 1;
            R[j - i + K - 1] = 1;
            L[j + i] = 1;
            Q[j] = i;

            if (j == K - 1) {
                countKostyuk++;
                printKostyukBoard(K, countKostyuk);
            }
            else {
                queen(j + 1, K);
            }

            S[i] = 0;
            R[j - i + K - 1] = 0;
            L[j + i] = 0;
        }
    }
}

int main() {
    int K;
    int board[MAX][MAX] = {0};

    printf("Введите количество ферзей K (от 1 до %d): ", MAX);

    if (scanf("%d", &K) != 1 || K < 1 || K > MAX) {
        printf("Неверное значение K.\n");
        return 1;
    }

    printf("\nПОЛНЫЙ ПЕРЕБОР\n");

    solveBruteForce(board, 0, K);

    printf("\nКоличество решений: %d\n", countBruteForce);

    printf("\nМЕТОД КОСТЮКА\n");

    queen(0, K);

    printf("\nКоличество решений: %d\n", countKostyuk);

    return 0;
}
