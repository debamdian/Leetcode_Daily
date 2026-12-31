class Solution {
public:
    int uniqueXorTriplets(vector<int>& nums) {
        const int MAXX = 2048;

        vector<bool> exist(MAXX, false);
        vector<int> vals;

        for (int x : nums) {
            if (!exist[x]) {
                exist[x] = true;
                vals.push_back(x);
            }
        }

        vector<bool> pairXor(MAXX, false);

        for (int a : vals) {
            for (int b : vals) {
                pairXor[a ^ b] = true;
            }
        }

        vector<bool> ans(MAXX, false);

        for (int px = 0; px < MAXX; px++) {
            if (!pairXor[px]) continue;
            for (int c : vals) {
                ans[px ^ c] = true;
            }
        }

        int res = 0;
        for (bool x : ans)
            res += x;

        return res;
    }
};