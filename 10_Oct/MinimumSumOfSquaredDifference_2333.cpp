class Solution {
public:
    long long minSumSquareDiff(vector<int>& nums1, vector<int>& nums2, int k1, int k2) {
        int n = nums1.size();
        long long k = 1LL * k1 + k2;
        vector<int> diff(n);

        long long total = 0;
        int mx = 0;

        for (int i = 0; i < n; i++) {
            diff[i] = abs(nums1[i] - nums2[i]);
            total += diff[i];
            mx = max(mx, diff[i]);
        }

        if (k >= total) return 0;

        int lo = 0, hi = mx;

        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            long long need = 0;

            for (int d : diff)
                need += max(0, d - mid);

            if (need <= k)
                hi = mid;
            else
                lo = mid + 1;
        }

        int x = lo;
        long long used = 0, ans = 0;

        for (int& d : diff) {
            if (d > x) {
                used += d - x;
                d = x;
            }
        }

        long long rem = k - used;

        for (int& d : diff) {
            if (rem > 0 && d == x && x > 0) {
                d--;
                rem--;
            }
            ans += 1LL * d * d;
        }

        return ans;
    }
};