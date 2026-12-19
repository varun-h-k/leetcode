#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void backtrack(char* num, int n, int target, int index, long currentVal, long prevOperand,
               char* path, int pathLen, char*** result, int* returnSize, int* capacity) {
    if (index == n) {
        if (currentVal == target) {
            if (*returnSize >= *capacity) {
                *capacity *= 2;
                *result = (char**)realloc(*result, (*capacity) * sizeof(char*));
            }
            path[pathLen] = '\0';
            (*result)[*returnSize] = strdup(path);
            (*returnSize)++;
        }
        return;
    }

    long currentOperand = 0;
    int startPathLen = pathLen;

    for (int i = index; i < n; i++) {
        // Prevent leading zeros (e.g., "05"), though single "0" is allowed
        if (i > index && num[index] == '0') {
            break;
        }

        currentOperand = currentOperand * 10 + (num[i] - '0');

        if (index == 0) {
            // First number in the expression (no preceding operator)
            int digitsCount = i - index + 1;
            memcpy(path + pathLen, num + index, digitsCount);
            backtrack(num, n, target, i + 1, currentOperand, currentOperand,
                      path, pathLen + digitsCount, result, returnSize, capacity);
        } else {
            int digitsCount = i - index + 1;

            // Addition '+'
            path[startPathLen] = '+';
            memcpy(path + startPathLen + 1, num + index, digitsCount);
            backtrack(num, n, target, i + 1, currentVal + currentOperand, currentOperand,
                      path, startPathLen + 1 + digitsCount, result, returnSize, capacity);

            // Subtraction '-'
            path[startPathLen] = '-';
            memcpy(path + startPathLen + 1, num + index, digitsCount);
            backtrack(num, n, target, i + 1, currentVal - currentOperand, -currentOperand,
                      path, startPathLen + 1 + digitsCount, result, returnSize, capacity);

            // Multiplication '*'
            // Undo previous operation and apply multiplication precedence
            path[startPathLen] = '*';
            memcpy(path + startPathLen + 1, num + index, digitsCount);
            long nextVal = (currentVal - prevOperand) + (prevOperand * currentOperand);
            backtrack(num, n, target, i + 1, nextVal, prevOperand * currentOperand,
                      path, startPathLen + 1 + digitsCount, result, returnSize, capacity);
        }
    }
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char** addOperators(char* num, int target, int* returnSize) {
    *returnSize = 0;
    int n = strlen(num);
    if (n == 0) return NULL;

    int capacity = 128;
    char** result = (char**)malloc(capacity * sizeof(char*));
    // Max length of expression is 2 * n (n digits + n-1 operators + null terminator)
    char* path = (char*)malloc((2 * n + 1) * sizeof(char));

    backtrack(num, n, target, 0, 0, 0, path, 0, &result, returnSize, &capacity);

    free(path);
    return result;
}

