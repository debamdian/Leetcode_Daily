class Solution {
public:
    bool isRotation(vector<int>& a, vector<int>& b) {
        int k = a.size();

        for (int shift = 0; shift < k; shift++) {
            bool ok = true;

            for (int j = 0; j < k; j++) {
                if (a[j] != b[(j + shift) % k]) {
                    ok = false;
                    break;
                }
            }

            if (ok) return true;
        }

        return false;
    }

    int sortableIntegers(vector<int>& nums) {
        int n = nums.size();
        vector<int> sorted = nums;
        sort(sorted.begin(), sorted.end());

        int ans = 0;

        for (int k = 1; k <= n; k++) {
            if (n % k != 0) continue;

            bool valid = true;

            for (int start = 0; start < n; start += k) {
                vector<int> a(nums.begin() + start,
                              nums.begin() + start + k);
                vector<int> b(sorted.begin() + start,
                              sorted.begin() + start + k);

                if (!isRotation(a, b)) {
                    valid = false;
                    break;
                }
            }

            if (valid) ans += k;
        }

        return ans;
    }
};