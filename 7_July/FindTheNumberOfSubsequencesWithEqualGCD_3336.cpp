class Solution {
public:
    static const int MOD = 1000000007;

    int subsequencePairCount(vector<int>& nums) {
        int MX = 200;

        vector<vector<int>> dp(MX + 1, vector<int>(MX + 1, 0));
        dp[0][0] = 1;

        for (int x : nums) {
            vector<vector<int>> ndp = dp;

            for (int g1 = 0; g1 <= MX; g1++) {
                for (int g2 = 0; g2 <= MX; g2++) {
                    if (dp[g1][g2] == 0) continue;

                    int ng1 = (g1 == 0 ? x : gcd(g1, x));
                    int ng2 = (g2 == 0 ? x : gcd(g2, x));

                    ndp[ng1][g2] += dp[g1][g2];
                    if (ndp[ng1][g2] >= MOD)
                        ndp[ng1][g2] -= MOD;

                    ndp[g1][ng2] += dp[g1][g2];
                    if (ndp[g1][ng2] >= MOD)
                        ndp[g1][ng2] -= MOD;
                }
            }

            dp.swap(ndp);
        }

        long long ans = 0;
        for (int g = 1; g <= MX; g++) {
            ans += dp[g][g];
        }

        return ans % MOD;
    }
};