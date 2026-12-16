#include <stdlib.h>
#include <string.h>

static void expand(const char* s, int n, int left, int right, int* cuts) {
    while (left >= 0 && right < n && s[left] == s[right]) {
        int candidate = (left == 0) ? 0 : cuts[left - 1] + 1;
        if (candidate < cuts[right]) {
            cuts[right] = candidate;
        }
        left--;
        right++;
    }
}

int minCut(char* s) {
    int n = (int)strlen(s);
    if (n <= 1) {
        return 0;
    }

    int* cuts = (int*)malloc((size_t)n * sizeof(int));
    if (!cuts) {
        return 0;
    }

    for (int i = 0; i < n; i++) {
        cuts[i] = i;
    }

    for (int center = 0; center < n; center++) {
        expand(s, n, center, center, cuts);     // Odd-length palindromes
        expand(s, n, center, center + 1, cuts); // Even-length palindromes
    }

    int ans = cuts[n - 1];
    free(cuts);
    return ans;
}

