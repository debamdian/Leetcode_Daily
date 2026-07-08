class Solution {
public:
    static const int MOD = 1e9 + 7;

    vector<int> sumAndMultiply(string s, vector<vector<int>>& queries) {
        int n = s.size();

        vector<long long> prefVal(n + 1, 0);
        vector<int> prefSum(n + 1, 0);
        vector<int> cnt(n + 1, 0);
        vector<long long> pow10(n + 1, 1);

        for (int i = 1; i <= n; i++)
            pow10[i] = (pow10[i - 1] * 10) % MOD;

        for (int i = 0; i < n; i++) {
            prefVal[i + 1] = prefVal[i];
            prefSum[i + 1] = prefSum[i];
            cnt[i + 1] = cnt[i];

            if (s[i] != '0') {
                int d = s[i] - '0';
                prefVal[i + 1] = (prefVal[i] * 10 + d) % MOD;
                prefSum[i + 1] += d;
                cnt[i + 1]++;
            }
        }

        vector<int> ans;

        for (auto &q : queries) {
            int l = q[0], r = q[1];
            int k = cnt[r + 1] - cnt[l];

            long long x = (prefVal[r + 1] - prefVal[l] * pow10[k] % MOD + MOD) % MOD;
            long long sum = prefSum[r + 1] - prefSum[l];

            ans.push_back((x * sum) % MOD);
        }

        return ans;
    }
};