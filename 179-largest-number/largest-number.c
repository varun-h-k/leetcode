#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom comparator: determines whether string (b + a) is greater than (a + b)
int compareStrings(const void* a, const void* b) {
    const char* strA = *(const char**)a;
    const char* strB = *(const char**)b;

    // Max length for two 32-bit integers concatenated is 20 chars + null terminator
    char ab[24];
    char ba[24];

    strcpy(ab, strA);
    strcat(ab, strB);

    strcpy(ba, strB);
    strcat(ba, strA);

    // Return positive if ba > ab so larger combinations come first
    return strcmp(ba, ab);
}

char* largestNumber(int* nums, int numsSize) {
    // Convert each integer to a string
    char** strNums = (char**)malloc(numsSize * sizeof(char*));
    int totalLength = 0;

    for (int i = 0; i < numsSize; i++) {
        strNums[i] = (char*)malloc(12 * sizeof(char));
        sprintf(strNums[i], "%d", nums[i]);
        totalLength += strlen(strNums[i]);
    }

    // Sort strings using the custom concatenation comparator
    qsort(strNums, numsSize, sizeof(char*), compareStrings);

    // Edge case: if the largest number is "0", the entire result is "0" (e.g., [0, 0])
    if (strNums[0][0] == '0') {
        for (int i = 0; i < numsSize; i++) {
            free(strNums[i]);
        }
        free(strNums);

        char* zeroRes = (char*)malloc(2 * sizeof(char));
        strcpy(zeroRes, "0");
        return zeroRes;
    }

    // Allocate memory for the final concatenated string
    char* result = (char*)malloc((totalLength + 1) * sizeof(char));
    result[0] = '\0';

    for (int i = 0; i < numsSize; i++) {
        strcat(result, strNums[i]);
        free(strNums[i]);
    }
    free(strNums);

    return result;
}
