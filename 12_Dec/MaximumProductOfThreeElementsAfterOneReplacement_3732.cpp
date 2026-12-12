class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();
        const long long M = 100000;

        vector<long long> a(nums.begin(), nums.end());

        sort(a.begin(), a.end());

        sort(a.begin(), a.end(), [](long long x, long long y) {
            return abs(x) > abs(y);
        });

        long long ans = M * abs(a[0]) * abs(a[1]);

        if (n >= 4) {
            sort(a.begin(), a.end());

            long long p1 = a[n - 1] * a[n - 2] * a[n - 3];
            long long p2 = a[0] * a[1] * a[n - 1];

            ans = max(ans, max(p1, p2));
        }

        return ans;
    }
};