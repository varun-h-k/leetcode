#include <stdbool.h>
#include <string.h>

bool isInterleave(char* s1, char* s2, char* s3) {
    int m = strlen(s1);
    int n = strlen(s2);
    int len3 = strlen(s3);

    // Quick length check
    if (m + n != len3) {
        return false;
    }

    // dp[j] represents whether s1[0..i-1] and s2[0..j-1] can form s3[0..i+j-1]
    // Since max length of s2 is 100, a fixed-size stack array avoids malloc overhead
    bool dp[101] = {false};

    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 && j == 0) {
                dp[j] = true;
            } else if (i == 0) {
                dp[j] = dp[j - 1] && (s2[j - 1] == s3[j - 1]);
            } else if (j == 0) {
                dp[j] = dp[j] && (s1[i - 1] == s3[i - 1]);
            } else {
                dp[j] = (dp[j] && s1[i - 1] == s3[i + j - 1]) || 
                        (dp[j - 1] && s2[j - 1] == s3[i + j - 1]);
            }
        }
    }

    return dp[n];
}
