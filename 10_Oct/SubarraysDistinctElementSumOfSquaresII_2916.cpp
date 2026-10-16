class Solution {
public:
    static const int MOD = 1e9 + 7;

    struct Node {
        long long sum = 0, sq = 0, lazy = 0;
    };

    vector<Node> st;
    int n;

    void apply(int p, int l, int r, long long x) {
        long long len = r - l + 1;

        st[p].sq = (st[p].sq + 2 * x % MOD * st[p].sum
                    + len % MOD * x % MOD * x) % MOD;

        st[p].sum = (st[p].sum + len * x) % MOD;
        st[p].lazy = (st[p].lazy + x) % MOD;
    }

    void push(int p, int l, int r) {
        if (st[p].lazy == 0 || l == r) return;

        int m = (l + r) / 2;
        long long x = st[p].lazy;

        apply(p * 2, l, m, x);
        apply(p * 2 + 1, m + 1, r, x);

        st[p].lazy = 0;
    }

    void update(int p, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) {
            apply(p, l, r, 1);
            return;
        }

        push(p, l, r);
        int m = (l + r) / 2;

        if (ql <= m)
            update(p * 2, l, m, ql, qr);

        if (qr > m)
            update(p * 2 + 1, m + 1, r, ql, qr);

        st[p].sum = (st[p * 2].sum + st[p * 2 + 1].sum) % MOD;
        st[p].sq = (st[p * 2].sq + st[p * 2 + 1].sq) % MOD;
    }

    int sumCounts(vector<int>& nums) {
        n = nums.size();
        st.resize(4 * n);

        unordered_map<int, int> last;
        long long ans = 0;

        for (int i = 0; i < n; i++) {
            int p = last.count(nums[i]) ? last[nums[i]] : -1;

            update(1, 0, n - 1, p + 1, i);
            ans = (ans + st[1].sq) % MOD;

            last[nums[i]] = i;
        }

        return ans;
    }
};