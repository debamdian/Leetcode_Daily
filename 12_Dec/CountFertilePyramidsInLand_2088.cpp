class Solution {
public:
    int countPyramids(vector<vector<int>>& grid, bool inverse) {
        int m = grid.size();
        int n = grid[0].size();

        vector<int> dp(n, 0), curr(n, 0);
        int ans = 0;

        for (int step = 0; step < m; step++) {
            int i = inverse ? step : m - 1 - step;

            fill(curr.begin(), curr.end(), 0);

            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 0) continue;

                int left = (j > 0) ? dp[j - 1] : 0;
                int mid = dp[j];
                int right = (j + 1 < n) ? dp[j + 1] : 0;

                curr[j] = 1 + min({left, mid, right});

                ans += curr[j] - 1;
            }

            dp.swap(curr);
        }

        return ans;
    }

    int countPyramids(vector<vector<int>>& grid) {
        return countPyramids(grid, false) +
               countPyramids(grid, true);
    }
};