class Solution {
public:
    int countDigitOne(int n) {
        long long count = 0;
        
        // Iterate through each digit position: 1 (ones), 10 (tens), 100 (hundreds), ...
        for (long long i = 1; i <= n; i *= 10) {
            long long divider = i * 10;
            
            // Count full cycles of '1's at the current position
            count += (n / divider) * i;
            
            // Add any remaining '1's from the partial cycle
            count += min(max(n % divider - i + 1, 0LL), i);
        }
        
        return count;
        
    }
};