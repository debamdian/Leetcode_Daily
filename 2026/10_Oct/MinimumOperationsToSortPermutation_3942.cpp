class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();

        int zero = find(nums.begin(), nums.end(), 0) - nums.begin();

        bool normal = true;
        for (int i = 0; i < n; i++) {
            if (nums[(zero + i) % n] != i) {
                normal = false;
                break;
            }
        }

        int ans = INT_MAX;

        if (normal) {
            ans = min(zero, n - zero + 2);
        }

        int idx = find(nums.begin(), nums.end(), n - 1) - nums.begin();
        bool reversed = true;

        for (int i = 0; i < n; i++) {
            if (nums[(idx + i) % n] != (n - 1 - i + n) % n) {
                reversed = false;
                break;
            }
        }

        if (reversed) {
            int r = (n - idx) % n;
            ans = min(ans, 1 + min(r, n - r));
        }

        return ans == INT_MAX ? -1 : ans;
    }
};