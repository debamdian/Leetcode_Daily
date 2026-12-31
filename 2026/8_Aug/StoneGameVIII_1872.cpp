class Solution {
public:
    int stoneGameVIII(vector<int>& stones) {
        int n = stones.size();

        long long sum = 0;
        for (int x : stones) {
            sum += x;
        }

        long long dp = sum;
        long long prefix = sum - stones[n - 1];

        for (int i = n - 2; i >= 1; i--) {
            dp = max(dp, prefix - dp);
            prefix -= stones[i];
        }

        return dp;
    }
};