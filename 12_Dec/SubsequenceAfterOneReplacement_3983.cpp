class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        vector<int> left(n + 1, m + 1);
        vector<int> right(n + 1, -1);

        left[0] = 0;

        for (int i = 0; i < n; i++) {
            int j = left[i];

            while (j < m && t[j] != s[i]) {
                j++;
            }

            if (j < m) {
                left[i + 1] = j + 1;
            }
        }

        if (left[n] <= m) return true;

        right[n] = m;

        for (int i = n - 1; i >= 0; i--) {
            int j = right[i + 1] - 1;

            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            if (j >= 0) {
                right[i] = j;
            }
        }

        for (int i = 0; i < n; i++) {
            if (left[i] <= m &&
                right[i + 1] >= 0 &&
                left[i] < right[i + 1]) {
                return true;
            }
        }

        return false;
    }
};