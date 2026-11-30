#include <string>

class Solution {
public:
    int numDecodings(std::string s) {
        if (s.empty() || s[0] == '0') {
            return 0;
        }

        int n = static_cast<int>(s.size());
        int prev2 = 1; // ways to decode up to i - 2 (empty prefix)
        int prev1 = 1; // ways to decode up to i - 1 (first char, non-zero)

        for (int i = 1; i < n; ++i) {
            int current = 0;

            // Single-digit decode (s[i] in '1'..'9')
            if (s[i] != '0') {
                current += prev1;
            }

            // Two-digit decode (s[i - 1..i] in "10".."26")
            int twoDigit = (s[i - 1] - '0') * 10 + (s[i] - '0');
            if (twoDigit >= 10 && twoDigit <= 26) {
                current += prev2;
            }

            // If neither single nor two-digit decode is valid, no way forward
            if (current == 0) {
                return 0;
            }

            prev2 = prev1;
            prev1 = current;
        }

        return prev1;
    }
};
