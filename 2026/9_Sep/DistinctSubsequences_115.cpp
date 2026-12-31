class Solution {
public:
    int numDistinct(string s, string t) {
        int n = s.size();
        int m = t.size();

        const long long LIMIT = INT_MAX;

        vector<long long> dp(m + 1, 0);
        dp[0] = 1;

        for (int i = 0; i < n; i++) {
            for (int j = m; j >= 1; j--) {
                if (s[i] == t[j - 1]) {

                    if (dp[j - 1] > LIMIT - dp[j])
                        dp[j] = LIMIT;
                    else
                        dp[j] += dp[j - 1];
                }
            }
        }

        return dp[m];
    }
};