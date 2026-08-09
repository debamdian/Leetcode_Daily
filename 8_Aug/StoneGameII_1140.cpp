class Solution {
public:
    int stoneGameII(vector<int>& piles) {
        int n = piles.size();

        vector<int> suffix(n + 1, 0);

        for (int i = n - 1; i >= 0; i--) {
            suffix[i] = suffix[i + 1] + piles[i];
        }

        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

        for (int i = n - 1; i >= 0; i--) {
            for (int M = n; M >= 1; M--) {

                if (i + 2 * M >= n) {
                    dp[i][M] = suffix[i];
                    continue;
                }

                int best = 0;

                for (int x = 1; x <= 2 * M && i + x <= n; x++) {
                    int nextM = max(M, x);

                    int opponent = dp[i + x][nextM];

                    best = max(best, suffix[i] - opponent);
                }

                dp[i][M] = best;
            }
        }

        return dp[0][1];
    }
};