class Solution {
public:
    int minOperations(vector<int>& nums, int x) {
        int n = nums.size();
        long long total = 0;

        for (int num : nums)
            total += num;

        long long target = total - x;

        if (target < 0)
            return -1;

        int l = 0, best = -1;
        long long sum = 0;

        for (int r = 0; r < n; r++) {
            sum += nums[r];

            while (l <= r && sum > target)
                sum -= nums[l++];

            if (sum == target)
                best = max(best, r - l + 1);
        }

        return best == -1 ? -1 : n - best;
    }
};