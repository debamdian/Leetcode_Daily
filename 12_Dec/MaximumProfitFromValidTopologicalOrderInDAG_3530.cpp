class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        int total = 1 << n;

        vector<int> pre(n, 0);

        for (auto& e : edges) {
            int u = e[0];
            int v = e[1];

            pre[v] |= (1 << u);
        }

        const long long NEG = LLONG_MIN / 4;

        vector<long long> dp(total, NEG);
        dp[0] = 0;

        for (int mask = 0; mask < total; mask++) {
            if (dp[mask] == NEG) continue;

            int pos = __builtin_popcount((unsigned)mask);

            for (int u = 0; u < n; u++) {
                if (mask & (1 << u)) continue;

                if ((pre[u] & mask) != pre[u]) continue;

                int newMask = mask | (1 << u);

                long long profit =
                    dp[mask] + 1LL * score[u] * (pos + 1);

                dp[newMask] = max(dp[newMask], profit);
            }
        }

        return dp[total - 1];
    }
};