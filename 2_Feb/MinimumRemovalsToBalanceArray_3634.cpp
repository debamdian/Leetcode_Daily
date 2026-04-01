class Solution {
public:
    int minRemoval(vector<int>& nums, int k) {
        int n = nums.size();
        sort(nums.begin(), nums.end());
        int l=0;
        int ans=n;
        if(n==1) return 0;

        for (int r = 0; r < n; r++) {
            while ((long long)nums[r] > (long long)k * nums[l]) {
                l++;
            }
            ans = min(ans, n - (r - l + 1));
        }

        return ans;
    }
};