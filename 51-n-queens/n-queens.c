#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

void backtrack(int row, int n, char **board, bool *cols, bool *diag1,
               bool *diag2, char ****res, int *returnSize,
               int **returnColumnSizes, int *capacity) {
    if (row == n) {
        if (*returnSize == *capacity) {
            *capacity *= 2;
            *res = (char ***)realloc(*res, (*capacity) * sizeof(char **));
            *returnColumnSizes =
                (int *)realloc(*returnColumnSizes, (*capacity) * sizeof(int));
        }

        char **solution = (char **)malloc(n * sizeof(char *));
        for (int i = 0; i < n; i++) {
            solution[i] = (char *)malloc((n + 1) * sizeof(char));
            strcpy(solution[i], board[i]);
        }

        (*res)[*returnSize] = solution;
        (*returnColumnSizes)[*returnSize] = n;
        (*returnSize)++;
        return;
    }

    for (int col = 0; col < n; col++) {
        int d1 = row - col + n - 1;
        int d2 = row + col;

        if (cols[col] || diag1[d1] || diag2[d2]) {
            continue;
        }

        board[row][col] = 'Q';
        cols[col] = diag1[d1] = diag2[d2] = true;

        backtrack(row + 1, n, board, cols, diag1, diag2, res, returnSize,
                  returnColumnSizes, capacity);

        board[row][col] = '.';
        cols[col] = diag1[d1] = diag2[d2] = false;
    }
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume
 * caller frees them.
 */
char ***solveNQueens(int n, int *returnSize, int **returnColumnSizes) {
    *returnSize = 0;
    int capacity = 16;

    char ***res = (char ***)malloc(capacity * sizeof(char **));
    *returnColumnSizes = (int *)malloc(capacity * sizeof(int));

    char **board = (char **)malloc(n * sizeof(char *));
    for (int i = 0; i < n; i++) {
        board[i] = (char *)malloc((n + 1) * sizeof(char));
        memset(board[i], '.', n);
        board[i][n] = '\0';
    }

    bool *cols = (bool *)calloc(n, sizeof(bool));
    bool *diag1 = (bool *)calloc(2 * n - 1, sizeof(bool));
    bool *diag2 = (bool *)calloc(2 * n - 1, sizeof(bool));

    backtrack(0, n, board, cols, diag1, diag2, &res, returnSize,
              returnColumnSizes, &capacity);

    for (int i = 0; i < n; i++) {
        free(board[i]);
    }
    free(board);
    free(cols);
    free(diag1);
    free(diag2);

    return res;
}
