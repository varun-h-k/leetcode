int numDistinct(char* s, char* t) {
    
       int n = (int)strlen(s);
    int m = (int)strlen(t);
    if (n < m) {
        return 0;
    }

    unsigned long long dp[m + 1];
    memset(dp, 0, sizeof(dp));
    dp[0] = 1; // 1 way to form an empty prefix of t

    for (int i = 0; i < n; i++) {
        for (int j = m; j >= 1; j--) {
            if (s[i] == t[j - 1]) {
                dp[j] += dp[j - 1];
            }
        }
    }

    return (int)dp[m];
}