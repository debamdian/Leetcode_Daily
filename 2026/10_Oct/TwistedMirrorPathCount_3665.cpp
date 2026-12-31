class Solution {
public:
    int uniquePaths(vector<vector<int>>& grid) {
        const int MOD = 1e9 + 7;

        int m = grid.size(), n = grid[0].size();
        int sz = m * n;

        vector<int> right(sz, -1), down(sz, -1);

        for (int sum = m + n - 2; sum >= 0; sum--) {
            for (int i = max(0, sum - n + 1);
                 i <= min(m - 1, sum); i++) {

                int j = sum - i;
                int id = i * n + j;

                if (grid[i][j] == 0) {
                    right[id] = down[id] = id;
                } else {
                    if (i + 1 < m)
                        right[id] = down[(i + 1) * n + j];

                    if (j + 1 < n)
                        down[id] = right[i * n + j + 1];
                }
            }
        }

        vector<int> dp(sz, 0);
        dp[0] = 1;

        for (int sum = 0; sum <= m + n - 2; sum++) {
            for (int i = max(0, sum - n + 1);
                 i <= min(m - 1, sum); i++) {

                int j = sum - i;
                int id = i * n + j;

                if (grid[i][j] == 1 || dp[id] == 0)
                    continue;

                int r = right[(i * n + j + 1 < sz && j + 1 < n)
                                  ? i * n + j + 1 : id];

                int d = down[(i + 1 < m) ? (i + 1) * n + j : id];

                if (j + 1 < n && r != -1) {
                    dp[r] = (dp[r] + dp[id]) % MOD;
                }

                if (i + 1 < m && d != -1) {
                    dp[d] = (dp[d] + dp[id]) % MOD;
                }
            }
        }

        return dp[sz - 1];
    }
};