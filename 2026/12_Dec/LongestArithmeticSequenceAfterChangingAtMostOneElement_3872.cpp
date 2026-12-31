class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> left(n, 1), right(n, 1);

        for (int i = 1; i < n; i++) {
            left[i] = 2;

            if (i >= 2 &&
                nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; i--) {
            right[i] = 2;

            if (i + 2 < n &&
                nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;

        for (int i = 0; i < n; i++) {
            ans = max(ans, left[i]);
        }

        for (int i = 0; i < n; i++) {

            if (i > 0) {
                ans = max(ans, left[i - 1] + 1);
            }

            if (i + 1 < n) {
                ans = max(ans, right[i + 1] + 1);
            }

            if (i > 0 && i + 1 < n) {
                int gap = nums[i + 1] - nums[i - 1];

                if (gap % 2 == 0) {
                    int d = gap / 2;

                    int L = 1, R = 1;

                    if (i >= 2 &&
                        nums[i - 1] - nums[i - 2] == d) {
                        L = left[i - 1];
                    }

                    if (i + 2 < n &&
                        nums[i + 2] - nums[i + 1] == d) {
                        R = right[i + 1];
                    }

                    ans = max(ans, L + 1 + R);
                }
            }
        }

        return ans;
    }
};