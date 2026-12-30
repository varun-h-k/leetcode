#include <stdlib.h>
#include <string.h>

int repeatedStringMatch(char* a, char* b) {
    int lenA = strlen(a);
    int lenB = strlen(b);
    
    // Minimum repeats needed so repeated string is at least as long as b
    int minRepeats = (lenB + lenA - 1) / lenA;
    int maxRepeats = minRepeats + 1;
    
    // Allocate enough memory for maxRepeats + null terminator
    char* repeated = (char*)malloc((maxRepeats * lenA + 1) * sizeof(char));
    repeated[0] = '\0';
    
    for (int i = 1; i <= maxRepeats; i++) {
        strcat(repeated, a);
        
        // Only check for substring once repeated length >= lenB
        if (i >= minRepeats && strstr(repeated, b) != NULL) {
            free(repeated);
            return i;
        }
    }
    
    free(repeated);
    return -1;
}
