class Solution {
public:
    multiset<int> low, high;
    long long sumLow = 0, sumHigh = 0;
    int target;

    void balance() {
        while (low.size() > target) {
            int x = *low.rbegin();
            low.erase(prev(low.end()));
            sumLow -= x;

            high.insert(x);
            sumHigh += x;
        }

        while (low.size() < target && !high.empty()) {
            int x = *high.begin();
            high.erase(high.begin());
            sumHigh -= x;

            low.insert(x);
            sumLow += x;
        }
    }

    void add(int x) {
        if (low.empty() || x <= *low.rbegin()) {
            low.insert(x);
            sumLow += x;
        } else {
            high.insert(x);
            sumHigh += x;
        }

        balance();
    }

    void remove(int x) {
        auto it = low.find(x);

        if (it != low.end()) {
            low.erase(it);
            sumLow -= x;
        } else {
            it = high.find(x);
            high.erase(it);
            sumHigh -= x;
        }

        balance();
    }

    long long getCost() {
        long long median = *low.rbegin();

        return median * (long long)low.size() - sumLow
             + sumHigh - median * (long long)high.size();
    }

    long long minOperations(vector<int>& nums, int x, int k) {
        int n = nums.size();
        target = (x + 1) / 2;
        vector<long long> cost(n - x + 1);

        for (int i = 0; i < x; i++)
            add(nums[i]);

        cost[0] = getCost();

        for (int i = x; i < n; i++) {
            remove(nums[i - x]);
            add(nums[i]);

            cost[i - x + 1] = getCost();
        }

        const long long INF = LLONG_MAX / 4;

        vector<vector<long long>> dp(
            n + 1, vector<long long>(k + 1, INF)
        );

        dp[0][0] = 0;

        for (int i = 1; i <= n; i++) {
            dp[i][0] = 0;

            for (int j = 1; j <= k; j++) {
                dp[i][j] = dp[i - 1][j];

                if (i >= x && dp[i - x][j - 1] != INF) {
                    dp[i][j] = min(
                        dp[i][j],
                        dp[i - x][j - 1] + cost[i - x]
                    );
                }
            }
        }

        return dp[n][k];
    }
};