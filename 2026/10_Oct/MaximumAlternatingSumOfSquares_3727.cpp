class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums) {
        sort(nums.begin(), nums.end(), [](int a, int b) {
            return abs(a) < abs(b);
        });

        int n = nums.size();
        long long ans = 0;

        for (int i = 0; i < n / 2; i++) {
            long long small = nums[i];
            long long large = nums[n - 1 - i];

            ans += large * large - small * small;
        }

        if (n % 2)
            ans += 1LL * nums[n / 2] * nums[n / 2];

        return ans;
    }
};