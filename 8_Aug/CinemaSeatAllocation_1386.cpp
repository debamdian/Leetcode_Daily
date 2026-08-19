class Solution {
public:
    int maxNumberOfFamilies(int n, vector<vector<int>>& reservedSeats) {
        unordered_map<int, int> mp;

        for (auto &seat : reservedSeats) {
            int row = seat[0];
            int col = seat[1];

            mp[row] |= (1 << col);
        }

        long long ans = 2LL * n;

        for (auto &[row, mask] : mp) {
            int groups = 0;

            if ((mask & (1 << 2)) == 0 &&
                (mask & (1 << 3)) == 0 &&
                (mask & (1 << 4)) == 0 &&
                (mask & (1 << 5)) == 0) {
                groups++;
            }

            if ((mask & (1 << 6)) == 0 &&
                (mask & (1 << 7)) == 0 &&
                (mask & (1 << 8)) == 0 &&
                (mask & (1 << 9)) == 0) {
                groups++;
            }

            if (groups == 0) {
                if ((mask & (1 << 4)) == 0 &&
                    (mask & (1 << 5)) == 0 &&
                    (mask & (1 << 6)) == 0 &&
                    (mask & (1 << 7)) == 0) {
                    groups = 1;
                }
            }

            ans -= 2;
            ans += groups;
        }

        return (int)ans;
    }
};