#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int* data;
    int size;
} ResultList;

ResultList memo[20][20];
int visited[20][20];

ResultList solve(char* expr, int start, int end) {
    if (visited[start][end]) {
        return memo[start][end];
    }

    ResultList res;
    res.data = NULL;
    res.size = 0;
    int capacity = 0;

    for (int i = start; i <= end; i++) {
        char op = expr[i];
        if (op == '+' || op == '-' || op == '*') {
            ResultList left = solve(expr, start, i - 1);
            ResultList right = solve(expr, i + 1, end);

            for (int l = 0; l < left.size; l++) {
                for (int r = 0; r < right.size; r++) {
                    if (res.size == capacity) {
                        capacity = (capacity == 0) ? 16 : capacity * 2;
                        res.data = (int*)realloc(res.data, capacity * sizeof(int));
                    }

                    if (op == '+') {
                        res.data[res.size++] = left.data[l] + right.data[r];
                    } else if (op == '-') {
                        res.data[res.size++] = left.data[l] - right.data[r];
                    } else if (op == '*') {
                        res.data[res.size++] = left.data[l] * right.data[r];
                    }
                }
            }
        }
    }

    // Base case: no operators found in this substring, parse the number
    if (res.size == 0) {
        int num = 0;
        for (int i = start; i <= end; i++) {
            num = num * 10 + (expr[i] - '0');
        }
        res.data = (int*)malloc(sizeof(int));
        res.data[0] = num;
        res.size = 1;
    }

    visited[start][end] = 1;
    memo[start][end] = res;
    return res;
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* diffWaysToCompute(char* expression, int* returnSize) {
    int len = strlen(expression);
    memset(visited, 0, sizeof(visited));

    ResultList finalRes = solve(expression, 0, len - 1);
    *returnSize = finalRes.size;

    // Copy result to a fresh array so memoization table can be freed safely
    int* ans = (int*)malloc(finalRes.size * sizeof(int));
    memcpy(ans, finalRes.data, finalRes.size * sizeof(int));

    for (int i = 0; i < len; i++) {
        for (int j = i; j < len; j++) {
            if (visited[i][j]) {
                free(memo[i][j].data);
            }
        }
    }

    return ans;
}
