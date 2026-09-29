class Solution {
public:
    bool hasValidPath(vector<vector<char>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int len = m + n - 1;

        if (len % 2)
            return false;

        vector<vector<vector<char>>> dp(
            m, vector<vector<char>>(n, vector<char>(len + 1, false))
        );

        int start = (grid[0][0] == '(' ? 1 : -1);

        if (start < 0)
            return false;

        dp[0][0][start] = true;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (i == 0 && j == 0)
                    continue;

                int add = (grid[i][j] == '(' ? 1 : -1);

                for (int b = 0; b <= len; b++) {
                    int prev = b - add;

                    if (prev < 0 || prev > len)
                        continue;

                    bool possible = false;

                    if (i > 0 && dp[i - 1][j][prev])
                        possible = true;

                    if (j > 0 && dp[i][j - 1][prev])
                        possible = true;

                    if (possible)
                        dp[i][j][b] = true;
                }
            }
        }

        return dp[m - 1][n - 1][0];
    }
};