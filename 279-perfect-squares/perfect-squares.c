#include <stdlib.h>
#include <limits.h>

int numSquares(int n) {
    // dp[i] stores the least number of perfect squares that sum to i
    int* dp = (int*)malloc((n + 1) * sizeof(int));
    
    // Base case: 0 requires 0 perfect squares
    dp[0] = 0;
    
    // Fill the dp array from 1 to n
    for (int i = 1; i <= n; i++) {
        dp[i] = INT_MAX;
        
        // Try every perfect square j*j less than or equal to i
        for (int j = 1; j * j <= i; j++) {
            int square = j * j;
            if (dp[i - square] + 1 < dp[i]) {
                dp[i] = dp[i - square] + 1;
            }
        }
    }
    
    int result = dp[n];
    free(dp); // Clean up allocated memory
    return result;
}
